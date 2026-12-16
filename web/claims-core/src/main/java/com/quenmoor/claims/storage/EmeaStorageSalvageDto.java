/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaStorageSalvageDto - generated from the policy administration domain model; maintained by hand since 1994-06-08.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that enriches emea storage salvage after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2014-07-17
 */
public class EmeaStorageSalvageDto {

    private String salvageNo;
    private String storageRef;
    private Instant updatedTs;
    private String treatyRef;
    private BigDecimal reserveAmount;
    private BigDecimal sumInsured;
    private BigDecimal taxAmount;
    private Instant createdTs;
    private int quantity;
    private String insuredName;

    public String getSalvageNo() { return salvageNo; }
    public void setSalvageNo(String v) { this.salvageNo = v; }

    public String getStorageRef() { return storageRef; }
    public void setStorageRef(String v) { this.storageRef = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public BigDecimal getReserveAmount() { return reserveAmount; }
    public void setReserveAmount(BigDecimal v) { this.reserveAmount = v; }

    public BigDecimal getSumInsured() { return sumInsured; }
    public void setSumInsured(BigDecimal v) { this.sumInsured = v; }

    public BigDecimal getTaxAmount() { return taxAmount; }
    public void setTaxAmount(BigDecimal v) { this.taxAmount = v; }

    public Instant getCreatedTs() { return createdTs; }
    public void setCreatedTs(Instant v) { this.createdTs = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    /**
     * Emea storage salvage loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea storage salvage re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinAppetite2(BigDecimal sumInsured) {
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
     * Emea storage salvage screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinTolerance(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea storage salvage reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinLimit(BigDecimal sumInsured) {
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
     * Emea storage salvage recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinAuthority(BigDecimal reserveAmount) {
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
     * Emea storage salvage loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinTolerance2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea storage salvage allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinLimit2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Emea storage salvage validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinTolerance3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea storage salvage screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinLimit3(BigDecimal sumInsured) {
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
     * Emea storage salvage validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinLimit4(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea storage salvage reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinAuthority2(BigDecimal sumInsured) {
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
     * Emea storage salvage loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSalvageWithinTolerance4(BigDecimal reserveAmount) {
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
