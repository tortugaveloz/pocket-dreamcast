// rasteriser statistics (simulation only): paste in place of the marker in rtl/gpun/isp_tile.sv before '// ---- S1' and build with +define+GPUN_STAT (see docs/gpu-new.md, slice D4)
`ifdef GPUN_STAT
    // ---- statistics of the rasteriser (simulation only): samples walked, covered, heads (before the row's first covered sample), and what a start at the previous row's first covered sample would save
    longint st_samp = 0, st_cov = 0, st_head = 0, st_rows = 0, st_erows = 0, st_tri = 0, st_saved = 0, st_saved2 = 0, st_skipclk = 0, st_stepcost = 0, st_clk = 0, st_busy = 0, st_ehead = 0, st_netri = 0, st_ctri = 0;
    longint hh [33]; longint hhs [33]; initial for (int i = 0; i < 33; i++) begin hh[i] = 0; hhs[i] = 0; end
    longint st_rrej_rows = 0, st_rrej_samp = 0, st_rrej_emp = 0; bit row_started; int row_seg0_n; bit row_rej;
    longint c_wv = 0, c_iss = 0, c_haz = 0, c_nov = 0, c_pidle = 0, c_p0wait = 0, c_wait_ready = 0, c_roidle = 0;
    always_ff @(posedge clk) if (!rst) begin
        if (w_v) c_wv <= c_wv + 1; if (w_iss) c_iss <= c_iss + 1; if (w_v && !w_adv) c_haz <= c_haz + 1;
        if (!w_v && !pipe_idle) c_nov <= c_nov + 1; if (pipe_idle) c_pidle <= c_pidle + 1;
        if (!w_v && !ro_v && !pipe_idle) c_roidle <= c_roidle + 1;
    end
    final $display("WALK wv=%0d iss=%0d haz=%0d notwalking_busy=%0d (of which ro_v=0: %0d) pipeidle=%0d", c_wv, c_iss, c_haz, c_nov, c_roidle, c_pidle);
    int lrow [32]; bit lhave [32]; int nrow [32]; int lastx [32]; int row_first; bit row_have; int row_n; int row_last; int tri_y0, tri_y1, tri_seg0, tri_seg1;
    wire st_cov_now = !w_e[0][EE-1] && !w_e[1][EE-1] && !w_e[2][EE-1];
    always_ff @(posedge clk) if (!rst) begin
        st_clk <= st_clk + 1;
        if (!pipe_idle) st_busy <= st_busy + 1;
        if (ro_take) begin
            st_tri <= st_tri + 1; row_have = 0; row_n = 0; row_last = 0; row_started = 0;
            for (int i = 0; i < 32; i++) begin lhave[i] = 0; nrow[i] = 0; lastx[i] = 0; end
            tri_y0 = bby0; tri_y1 = bby1; tri_seg0 = bseg0; tri_seg1 = bseg1;
        end
        if (w_v) begin
            if (!row_started) begin
                // the start of a row: is the row's right end (segment w_seg1) outside an edge whose step in x is positive (not negative)
                logic r; r = 1'b0;
                for (int e = 0; e < 3; e++) begin
                    logic signed [EE-1:0] er;
                    er = w_e[e] + (EE'(w_edx[e]) * EE'(w_seg1 - w_seg));
                    if (!w_edx[e][24] && er[EE-1]) r = 1'b1;
                end
                row_rej = r; row_started = 1;
            end
            if (w_iss) begin
                st_samp <= st_samp + 1; row_n = row_n + 1; row_last = w_seg;
                if (st_cov_now) begin st_cov <= st_cov + 1; if (!row_have) begin row_have = 1; row_first = w_seg; end end
            end
            if (w_adv && w_rdone) begin   // the row ends
                st_rows <= st_rows + 1; if (skip_row) st_skipclk <= st_skipclk + 1;
                nrow[w_y] = row_n; lastx[w_y] = row_last;
                if (row_have) begin lrow[w_y] = row_first; lhave[w_y] = 1; st_head <= st_head + (row_first - w_seg0); end
                else begin st_erows <= st_erows + 1; st_head <= st_head + row_n; st_ehead <= st_ehead + row_n; end
                begin int hl; hl = row_have ? (row_first - w_seg0) : row_n; hh[hl] = hh[hl] + 1; hhs[hl] = hhs[hl] + hl; end
                if (row_rej) begin st_rrej_rows <= st_rrej_rows + 1; st_rrej_samp <= st_rrej_samp + row_n; if (!row_have) st_rrej_emp <= st_rrej_emp + 1; end
                row_started = 0;
                row_have = 0; row_n = 0;
                if (w_last) begin
                    // the valley: the row of the smallest first-covered sample
                    int ys; int bestx; int prev; int sv; int sv2; int n_ne; int st;
                    ys = -1; bestx = 99; n_ne = 0;
                    for (int y = tri_y0; y <= tri_y1; y++) if (lhave[y]) begin n_ne++; if (lrow[y] < bestx) begin bestx = lrow[y]; ys = y; end end
                    sv = 0; sv2 = 0;
                    if (ys >= 0) begin
                        prev = lrow[ys];
                        for (int y = ys + 1; y <= tri_y1; y++) begin
                            st = prev; sv += nrow[y] - ((lastx[y] - st + 1 > 0 && nrow[y] > 0) ? (lastx[y] - st + 1) : 0);
                            if (y > ys + 1) sv2 += nrow[y] - ((lastx[y] - st + 1 > 0 && nrow[y] > 0) ? (lastx[y] - st + 1) : 0);
                            if (lhave[y]) prev = lrow[y];
                        end
                        prev = lrow[ys];
                        for (int y = ys - 1; y >= tri_y0; y--) begin
                            st = prev; sv += nrow[y] - ((lastx[y] - st + 1 > 0 && nrow[y] > 0) ? (lastx[y] - st + 1) : 0);
                            if (y < ys - 1) sv2 += nrow[y] - ((lastx[y] - st + 1 > 0 && nrow[y] > 0) ? (lastx[y] - st + 1) : 0);
                            if (lhave[y]) prev = lrow[y];
                        end
                        st_ctri <= st_ctri + 1;
                    end else st_netri <= st_netri + 1;
                    st_saved <= st_saved + sv; st_saved2 <= st_saved2 + sv2;
                    st_stepcost <= st_stepcost + (ys >= 0 ? (ys - tri_y0) : 0);
                end
            end
        end
    end
    final begin for (int i = 0; i < 33; i++) $display("HH %0d rows=%0d samples=%0d", i, hh[i], hhs[i]); end
    final $display("RREJ rows=%0d samples=%0d emptyrows=%0d", st_rrej_rows, st_rrej_samp, st_rrej_emp);
    final $display("ISPSTAT tri=%0d withcov=%0d nocov=%0d rows=%0d erows=%0d skipclk=%0d samples=%0d covered=%0d heads=%0d eheads=%0d saved=%0d saved2=%0d stepcost=%0d clk=%0d busy=%0d", st_tri, st_ctri, st_netri, st_rows, st_erows, st_skipclk, st_samp, st_cov, st_head, st_ehead, st_saved, st_saved2, st_stepcost, st_clk, st_busy);
`endif
