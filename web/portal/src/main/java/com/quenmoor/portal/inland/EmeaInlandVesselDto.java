/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaInlandVesselDto - generated from the policy administration domain model; maintained by hand since 2015-06-09.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that re-rates emea inland vessel for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2018-06-16
 */
public class EmeaInlandVesselDto {

    private String vesselNo;
    private String inlandRef;
    private BigDecimal deductibleAmount;
    private String voyageRef;
    private String insuredName;
    private BigDecimal taxAmount;
    private BigDecimal ratePct;
    private LocalDate expiryDate;
    private Instant updatedTs;
    private int quantity;
    private BigDecimal netAmount;
    private boolean approvedFlag;

    public String getVesselNo() { return vesselNo; }
    public void setVesselNo(String v) { this.vesselNo = v; }

    public String getInlandRef() { return inlandRef; }
    public void setInlandRef(String v) { this.inlandRef = v; }

    public BigDecimal getDeductibleAmount() { return deductibleAmount; }
    public void setDeductibleAmount(BigDecimal v) { this.deductibleAmount = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public BigDecimal getTaxAmount() { return taxAmount; }
    public void setTaxAmount(BigDecimal v) { this.taxAmount = v; }

    public BigDecimal getRatePct() { return ratePct; }
    public void setRatePct(BigDecimal v) { this.ratePct = v; }

    public LocalDate getExpiryDate() { return expiryDate; }
    public void setExpiryDate(LocalDate v) { this.expiryDate = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public BigDecimal getNetAmount() { return netAmount; }
    public void setNetAmount(BigDecimal v) { this.netAmount = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    /**
     * Emea inland vessel recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandVesselWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea inland vessel loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandVesselWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea inland vessel validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandVesselWithinAuthority(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
