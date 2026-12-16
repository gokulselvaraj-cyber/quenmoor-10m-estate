/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityReconciliationDto - generated from the policy administration domain model; maintained by hand since 2015-09-23.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that extracts liability reconciliation when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2019-10-27
 */
public class LiabilityReconciliationDto {

    private String reconciliationNo;
    private String liabilityRef;
    private String voyageRef;
    private BigDecimal deductibleAmount;
    private boolean cancelledFlag;
    private LocalDate settlementDate;
    private int priority;
    private String insuredName;
    private String createdBy;
    private BigDecimal reserveAmount;

    public String getReconciliationNo() { return reconciliationNo; }
    public void setReconciliationNo(String v) { this.reconciliationNo = v; }

    public String getLiabilityRef() { return liabilityRef; }
    public void setLiabilityRef(String v) { this.liabilityRef = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public BigDecimal getDeductibleAmount() { return deductibleAmount; }
    public void setDeductibleAmount(BigDecimal v) { this.deductibleAmount = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public int getPriority() { return priority; }
    public void setPriority(int v) { this.priority = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public BigDecimal getReserveAmount() { return reserveAmount; }
    public void setReserveAmount(BigDecimal v) { this.reserveAmount = v; }

    /**
     * Liability reconciliation flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinAppetite(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability reconciliation flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinAppetite2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability reconciliation re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinLimit3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinLimit4(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability reconciliation archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinLimit5(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinAppetite3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability reconciliation archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinCapacity2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinCapacity3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinTolerance2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinAppetite4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability reconciliation approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReconciliationWithinLimit6(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
