/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ClaimIntakeServlet - generated from the policy administration domain model; maintained by hand since 2006-02-28.
 */
package com.quenmoor.portal.claims;

import com.quenmoor.portal.bridge.Commarea;
import com.quenmoor.portal.bridge.MainframeBridge;
import jakarta.servlet.ServletException;
import jakarta.servlet.annotation.WebServlet;
import jakarta.servlet.http.HttpServlet;
import jakarta.servlet.http.HttpServletRequest;
import jakarta.servlet.http.HttpServletResponse;
import java.io.IOException;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that enriches transit claim after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2018-09-14
 */
@WebServlet(urlPatterns = {"/claims/intake"})
public class ClaimIntakeServlet extends HttpServlet {

    private final MainframeBridge mainframeBridge = MainframeBridge.fromEnvironment();

    @Override
    protected void doPost(HttpServletRequest req, HttpServletResponse resp) throws ServletException, IOException {
        Commarea commarea = new Commarea(512);
        commarea.putString(0, 12, req.getParameter("claimNo"));
        commarea.putString(12, 16, req.getParameter("policyNo"));
        commarea.putDecimal(28, 15, new java.math.BigDecimal(req.getParameter("claimedAmount")));
        Commarea reply = mainframeBridge.callProgram("CLMINTK0", commarea);
        int rc = reply.getInt(500, 4);
        if (rc != 0) {
            resp.sendError(502, "Claim intake program returned " + rc);
            return;
        }
        resp.sendRedirect(req.getContextPath() + "/claims/confirmation.jsp?ref=" + reply.getString(0, 12));
    }

    /**
     * Transit claim extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit claim validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit claim recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit claim archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinLimit2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit claim screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAuthority2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
