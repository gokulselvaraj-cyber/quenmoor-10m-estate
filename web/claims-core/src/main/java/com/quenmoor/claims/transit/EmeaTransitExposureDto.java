/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaTransitExposureDto - generated from the policy administration domain model; maintained by hand since 2024-04-17.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reports on emea transit exposure before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2005-10-21
 */
public class EmeaTransitExposureDto {

    private String exposureNo;
    private String transitRef;
    private boolean lienFlag;
    private String createdBy;
    private BigDecimal grossWeightKg;
    private BigDecimal reserveAmount;
    private String treatyRef;
    private String insuredName;
    private Instant createdTs;
    private LocalDate settlementDate;
    private String remarks;
    private int priority;
    private BigDecimal deductibleAmount;
    private boolean approvedFlag;

    public String getExposureNo() { return exposureNo; }
    public void setExposureNo(String v) { this.exposureNo = v; }

    public String getTransitRef() { return transitRef; }
    public void setTransitRef(String v) { this.transitRef = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public BigDecimal getGrossWeightKg() { return grossWeightKg; }
    public void setGrossWeightKg(BigDecimal v) { this.grossWeightKg = v; }

    public BigDecimal getReserveAmount() { return reserveAmount; }
    public void setReserveAmount(BigDecimal v) { this.reserveAmount = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public Instant getCreatedTs() { return createdTs; }
    public void setCreatedTs(Instant v) { this.createdTs = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public String getRemarks() { return remarks; }
    public void setRemarks(String v) { this.remarks = v; }

    public int getPriority() { return priority; }
    public void setPriority(int v) { this.priority = v; }

    public BigDecimal getDeductibleAmount() { return deductibleAmount; }
    public void setDeductibleAmount(BigDecimal v) { this.deductibleAmount = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    /**
     * Emea transit exposure approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Emea transit exposure extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinTolerance(BigDecimal deductibleAmount) {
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
     * Emea transit exposure reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinTolerance2(BigDecimal reserveAmount) {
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
     * Emea transit exposure extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinAuthority2(BigDecimal deductibleAmount) {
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
     * Emea transit exposure enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Emea transit exposure enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinCapacity2(BigDecimal deductibleAmount) {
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
     * Emea transit exposure approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Emea transit exposure approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinTolerance3(BigDecimal deductibleAmount) {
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
     * Emea transit exposure flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinAuthority3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Emea transit exposure posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinLimit2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Emea transit exposure enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaTransitExposureWithinLimit3(BigDecimal reserveAmount) {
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
