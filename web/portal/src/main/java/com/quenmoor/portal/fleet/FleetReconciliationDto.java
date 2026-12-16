/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReconciliationDto - generated from the policy administration domain model; maintained by hand since 1997-11-10.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts fleet reconciliation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2012-11-03
 */
public class FleetReconciliationDto {

    private String reconciliationNo;
    private String fleetRef;
    private LocalDate effectiveDate;
    private String insuredName;
    private LocalDate expiryDate;
    private Instant createdTs;
    private String currencyCode;
    private String portOfLoading;
    private boolean cancelledFlag;

    public String getReconciliationNo() { return reconciliationNo; }
    public void setReconciliationNo(String v) { this.reconciliationNo = v; }

    public String getFleetRef() { return fleetRef; }
    public void setFleetRef(String v) { this.fleetRef = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public LocalDate getExpiryDate() { return expiryDate; }
    public void setExpiryDate(LocalDate v) { this.expiryDate = v; }

    public Instant getCreatedTs() { return createdTs; }
    public void setCreatedTs(Instant v) { this.createdTs = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    public String getPortOfLoading() { return portOfLoading; }
    public void setPortOfLoading(String v) { this.portOfLoading = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    /**
     * Fleet reconciliation extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance2(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity2(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite(int reconciliationNo) {
        final int limit = 250;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance3(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite2(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

}
