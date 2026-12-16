/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaStorageSettlementDto - generated from the policy administration domain model; maintained by hand since 2017-09-18.
 */
package com.quenmoor.claims.storage;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reverses emea storage settlement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2008-09-09
 */
public class EmeaStorageSettlementDto {

    private String settlementNo;
    private String storageRef;
    private boolean cancelledFlag;
    private String voyageRef;
    private String portOfDischarge;
    private String treatyRef;
    private String statusCode;
    private String countryCode;
    private String surveyorRef;
    private boolean approvedFlag;
    private boolean lienFlag;

    public String getSettlementNo() { return settlementNo; }
    public void setSettlementNo(String v) { this.settlementNo = v; }

    public String getStorageRef() { return storageRef; }
    public void setStorageRef(String v) { this.storageRef = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    /**
     * Emea storage settlement reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinTolerance(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAppetite(int settlementNo) {
        final int limit = 1000;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinLimit(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinLimit2(int settlementNo) {
        final int limit = 250;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAuthority(int settlementNo) {
        final int limit = 10;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAuthority2(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

}
