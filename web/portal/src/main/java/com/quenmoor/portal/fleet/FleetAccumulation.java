/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAccumulation - generated from the policy administration domain model; maintained by hand since 2015-02-28.
 */
package com.quenmoor.portal.fleet;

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
 * Component that reconciles fleet accumulation for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2001-07-20
 */
@Entity
@Table(name = "FLEET_ACCUMULATION", schema = "QNM")
public class FleetAccumulation {

    @Id
    @Column(name = "ACCUMULATION_NO", length = 12)
    private String accumulationNo;

    @Column(name = "FLEET_REF", length = 10)
    private String fleetRef;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "GROSS_WEIGHT_KG")
    private BigDecimal grossWeightKg;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    protected FleetAccumulation() {
        // required by the persistence provider
    }

    public String getAccumulationNo() {
        return accumulationNo;
    }

    public void setAccumulationNo(String accumulationNo) {
        this.accumulationNo = accumulationNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public BigDecimal getGrossWeightKg() {
        return grossWeightKg;
    }

    public void setGrossWeightKg(BigDecimal grossWeightKg) {
        this.grossWeightKg = grossWeightKg;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    /**
     * Fleet accumulation re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinAuthority(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet accumulation re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinLimit(BigDecimal grossWeightKg) {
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
     * Fleet accumulation enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinAppetite(BigDecimal grossWeightKg) {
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
