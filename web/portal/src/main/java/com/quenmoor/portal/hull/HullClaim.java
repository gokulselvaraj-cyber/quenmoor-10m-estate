/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullClaim - generated from the policy administration domain model; maintained by hand since 2022-02-14.
 */
package com.quenmoor.portal.hull;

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
 * Component that reverses hull claim for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-03-05
 */
@Entity
@Table(name = "HULL_CLAIM", schema = "QNM")
public class HullClaim {

    @Id
    @Column(name = "CLAIM_NO", length = 12)
    private String claimNo;

    @Column(name = "HULL_REF", length = 16)
    private String hullRef;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    protected HullClaim() {
        // required by the persistence provider
    }

    public String getClaimNo() {
        return claimNo;
    }

    public void setClaimNo(String claimNo) {
        this.claimNo = claimNo;
    }

    public String getHullRef() {
        return hullRef;
    }

    public void setHullRef(String hullRef) {
        this.hullRef = hullRef;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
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

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public BigDecimal getRatePct() {
        return ratePct;
    }

    public void setRatePct(BigDecimal ratePct) {
        this.ratePct = ratePct;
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

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    /**
     * Hull claim reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullClaimWithinAppetite(BigDecimal sumInsured) {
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
     * Hull claim approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullClaimWithinTolerance(BigDecimal sumInsured) {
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
     * Hull claim re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullClaimWithinTolerance2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
