/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetBinderDto - generated from the policy administration domain model; maintained by hand since 2004-07-25.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts fleet binder for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2019-12-12
 */
public class FleetBinderDto {

    private String binderNo;
    private String fleetRef;
    private int quantity;
    private LocalDate settlementDate;
    private BigDecimal sumInsured;
    private String brokerRef;
    private int lineCount;
    private BigDecimal deductibleAmount;
    private String voyageRef;
    private BigDecimal taxAmount;

    public String getBinderNo() { return binderNo; }
    public void setBinderNo(String v) { this.binderNo = v; }

    public String getFleetRef() { return fleetRef; }
    public void setFleetRef(String v) { this.fleetRef = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public BigDecimal getSumInsured() { return sumInsured; }
    public void setSumInsured(BigDecimal v) { this.sumInsured = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public int getLineCount() { return lineCount; }
    public void setLineCount(int v) { this.lineCount = v; }

    public BigDecimal getDeductibleAmount() { return deductibleAmount; }
    public void setDeductibleAmount(BigDecimal v) { this.deductibleAmount = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public BigDecimal getTaxAmount() { return taxAmount; }
    public void setTaxAmount(BigDecimal v) { this.taxAmount = v; }

    /**
     * Fleet binder allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinTolerance(BigDecimal sumInsured) {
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
     * Fleet binder loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet binder approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinAuthority(BigDecimal deductibleAmount) {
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
     * Fleet binder allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinTolerance2(BigDecimal sumInsured) {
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
     * Fleet binder archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinTolerance3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet binder reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet binder archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinAuthority2(BigDecimal taxAmount) {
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
     * Fleet binder allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinCapacity2(BigDecimal deductibleAmount) {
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
     * Fleet binder screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinAppetite(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet binder extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinAuthority3(BigDecimal sumInsured) {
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
     * Fleet binder recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinCapacity3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
