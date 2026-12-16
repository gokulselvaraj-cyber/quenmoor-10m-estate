/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaFleetStatement - generated from the policy administration domain model; maintained by hand since 2018-07-07.
 */
package com.quenmoor.claims.fleet;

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
 * Component that archives emea fleet statement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1996-11-07
 */
@Entity
@Table(name = "EMEA_FLEET_STATEMENT", schema = "QNM")
public class EmeaFleetStatement {

    @Id
    @Column(name = "STATEMENT_NO", length = 12)
    private String statementNo;

    @Column(name = "FLEET_REF", length = 12)
    private String fleetRef;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "REMARKS", length = 120)
    private String remarks;

    protected EmeaFleetStatement() {
        // required by the persistence provider
    }

    public String getStatementNo() {
        return statementNo;
    }

    public void setStatementNo(String statementNo) {
        this.statementNo = statementNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getRemarks() {
        return remarks;
    }

    public void setRemarks(String remarks) {
        this.remarks = remarks;
    }

    /**
     * Emea fleet statement reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaFleetStatementWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea fleet statement loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaFleetStatementWithinAuthority(BigDecimal deductibleAmount) {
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
     * Emea fleet statement loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaFleetStatementWithinLimit(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea fleet statement extracts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaFleetStatementWithinTolerance(BigDecimal netAmount) {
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
