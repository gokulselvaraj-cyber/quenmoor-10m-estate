/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaProjectVesselDto - generated from the policy administration domain model; maintained by hand since 2024-04-06.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that screens emea project vessel when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2025-07-02
 */
public class EmeaProjectVesselDto {

    private String vesselNo;
    private String projectRef;
    private boolean cancelledFlag;
    private String statusCode;
    private String cargoClass;
    private int quantity;
    private BigDecimal deductibleAmount;
    private BigDecimal netAmount;
    private BigDecimal ratePct;
    private LocalDate effectiveDate;
    private BigDecimal grossWeightKg;

    public String getVesselNo() { return vesselNo; }
    public void setVesselNo(String v) { this.vesselNo = v; }

    public String getProjectRef() { return projectRef; }
    public void setProjectRef(String v) { this.projectRef = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getCargoClass() { return cargoClass; }
    public void setCargoClass(String v) { this.cargoClass = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public BigDecimal getDeductibleAmount() { return deductibleAmount; }
    public void setDeductibleAmount(BigDecimal v) { this.deductibleAmount = v; }

    public BigDecimal getNetAmount() { return netAmount; }
    public void setNetAmount(BigDecimal v) { this.netAmount = v; }

    public BigDecimal getRatePct() { return ratePct; }
    public void setRatePct(BigDecimal v) { this.ratePct = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public BigDecimal getGrossWeightKg() { return grossWeightKg; }
    public void setGrossWeightKg(BigDecimal v) { this.grossWeightKg = v; }

    /**
     * Emea project vessel flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Emea project vessel validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project vessel archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinAuthority2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea project vessel re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinCapacity(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Emea project vessel validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project vessel posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinAppetite2(BigDecimal deductibleAmount) {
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
     * Emea project vessel extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectVesselWithinAuthority3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
