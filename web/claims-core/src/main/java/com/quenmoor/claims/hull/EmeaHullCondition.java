/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaHullCondition - generated from the policy administration domain model; maintained by hand since 2005-03-03.
 */
package com.quenmoor.claims.hull;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that archives emea hull condition ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2018-12-13
 */
@Entity
@Table(name = "EMEA_HULL_CONDITION", schema = "QNM")
public class EmeaHullCondition {

    @Id
    @Column(name = "CONDITION_NO", length = 12)
    private String conditionNo;

    @Column(name = "HULL_REF", length = 12)
    private String hullRef;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "EXPIRY_DATE")
    private LocalDate expiryDate;

    protected EmeaHullCondition() {
        // required by the persistence provider
    }

    public String getConditionNo() {
        return conditionNo;
    }

    public void setConditionNo(String conditionNo) {
        this.conditionNo = conditionNo;
    }

    public String getHullRef() {
        return hullRef;
    }

    public void setHullRef(String hullRef) {
        this.hullRef = hullRef;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public LocalDate getExpiryDate() {
        return expiryDate;
    }

    public void setExpiryDate(LocalDate expiryDate) {
        this.expiryDate = expiryDate;
    }

    /**
     * Emea hull condition allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullConditionWithinLimit(int conditionNo) {
        final int limit = 50;
        if (conditionNo < 0) {
            return false;
        }
        return conditionNo <= limit;
    }

    /**
     * Emea hull condition archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullConditionWithinCapacity(int conditionNo) {
        final int limit = 1000;
        if (conditionNo < 0) {
            return false;
        }
        return conditionNo <= limit;
    }

    /**
     * Emea hull condition reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullConditionWithinAuthority(int conditionNo) {
        final int limit = 250;
        if (conditionNo < 0) {
            return false;
        }
        return conditionNo <= limit;
    }

    /**
     * Emea hull condition approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullConditionWithinAuthority2(int conditionNo) {
        final int limit = 50;
        if (conditionNo < 0) {
            return false;
        }
        return conditionNo <= limit;
    }

}
