/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceStatementDto - generated from the policy administration domain model; maintained by hand since 2008-08-01.
 */
package com.quenmoor.claims.reinsurance;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that extracts reinsurance statement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-07-13
 */
public class ReinsuranceStatementDto {

    private String statementNo;
    private String reinsuranceRef;
    private String portOfDischarge;
    private String insuredName;
    private String vesselName;
    private String countryCode;
    private String statusCode;
    private String currencyCode;
    private String surveyorRef;
    private boolean cancelledFlag;

    public String getStatementNo() { return statementNo; }
    public void setStatementNo(String v) { this.statementNo = v; }

    public String getReinsuranceRef() { return reinsuranceRef; }
    public void setReinsuranceRef(String v) { this.reinsuranceRef = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getVesselName() { return vesselName; }
    public void setVesselName(String v) { this.vesselName = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    /**
     * Reinsurance statement enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority2(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority3(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite2(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

}
