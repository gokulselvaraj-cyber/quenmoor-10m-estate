/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaInlandAccumulation - generated from the policy administration domain model; maintained by hand since 1994-09-21.
 */
package com.quenmoor.portal.inland;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reconciles emea inland accumulation for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2004-08-14
 */
@Entity
@Table(name = "EMEA_INLAND_ACCUMULATION", schema = "QNM")
public class EmeaInlandAccumulation {

    @Id
    @Column(name = "ACCUMULATION_NO", length = 12)
    private String accumulationNo;

    @Column(name = "INLAND_REF", length = 16)
    private String inlandRef;

    @Column(name = "RESERVE_AMOUNT")
    private BigDecimal reserveAmount;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "GROSS_WEIGHT_KG")
    private BigDecimal grossWeightKg;

    protected EmeaInlandAccumulation() {
        // required by the persistence provider
    }

    public String getAccumulationNo() {
        return accumulationNo;
    }

    public void setAccumulationNo(String accumulationNo) {
        this.accumulationNo = accumulationNo;
    }

    public String getInlandRef() {
        return inlandRef;
    }

    public void setInlandRef(String inlandRef) {
        this.inlandRef = inlandRef;
    }

    public BigDecimal getReserveAmount() {
        return reserveAmount;
    }

    public void setReserveAmount(BigDecimal reserveAmount) {
        this.reserveAmount = reserveAmount;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public BigDecimal getGrossWeightKg() {
        return grossWeightKg;
    }

    public void setGrossWeightKg(BigDecimal grossWeightKg) {
        this.grossWeightKg = grossWeightKg;
    }

    /**
     * Emea inland accumulation archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandAccumulationWithinLimit(BigDecimal sumInsured) {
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
     * Emea inland accumulation reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandAccumulationWithinLimit2(BigDecimal reserveAmount) {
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
     * Emea inland accumulation validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandAccumulationWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea inland accumulation reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandAccumulationWithinCapacity(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea inland accumulation reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandAccumulationWithinAuthority(BigDecimal sumInsured) {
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
     * Emea inland accumulation recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandAccumulationWithinLimit3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
