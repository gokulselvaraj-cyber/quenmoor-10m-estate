/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInsuredDto - generated from the policy administration domain model; maintained by hand since 2017-04-11.
 */
package com.quenmoor.claims.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that archives transit insured so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-07-04
 */
public class TransitInsuredDto {

    private String insuredNo;
    private String transitRef;
    private String remarks;
    private LocalDate effectiveDate;
    private LocalDate settlementDate;
    private String createdBy;
    private String surveyorRef;
    private boolean approvedFlag;
    private String countryCode;
    private boolean lienFlag;

    public String getInsuredNo() { return insuredNo; }
    public void setInsuredNo(String v) { this.insuredNo = v; }

    public String getTransitRef() { return transitRef; }
    public void setTransitRef(String v) { this.transitRef = v; }

    public String getRemarks() { return remarks; }
    public void setRemarks(String v) { this.remarks = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    /**
     * Transit insured archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit2(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

}
