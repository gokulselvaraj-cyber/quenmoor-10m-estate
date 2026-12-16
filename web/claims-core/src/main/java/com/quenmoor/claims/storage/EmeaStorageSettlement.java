/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaStorageSettlement - generated from the policy administration domain model; maintained by hand since 2016-10-11.
 */
package com.quenmoor.claims.storage;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that allocates emea storage settlement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2012-08-10
 */
@Entity
@Table(name = "EMEA_STORAGE_SETTLEMENT", schema = "QNM")
public class EmeaStorageSettlement {

    @Id
    @Column(name = "SETTLEMENT_NO", length = 12)
    private String settlementNo;

    @Column(name = "STORAGE_REF", length = 12)
    private String storageRef;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    protected EmeaStorageSettlement() {
        // required by the persistence provider
    }

    public String getSettlementNo() {
        return settlementNo;
    }

    public void setSettlementNo(String settlementNo) {
        this.settlementNo = settlementNo;
    }

    public String getStorageRef() {
        return storageRef;
    }

    public void setStorageRef(String storageRef) {
        this.storageRef = storageRef;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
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

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    /**
     * Emea storage settlement screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity(int settlementNo) {
        final int limit = 20000;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement reverses after the broker amends the slip.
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
     * Emea storage settlement reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity2(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAuthority2(int settlementNo) {
        final int limit = 10;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity3(int settlementNo) {
        final int limit = 250;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity4(int settlementNo) {
        final int limit = 10;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAuthority3(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAppetite(int settlementNo) {
        final int limit = 50;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity5(int settlementNo) {
        final int limit = 10;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAppetite2(int settlementNo) {
        final int limit = 250;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinLimit(int settlementNo) {
        final int limit = 250;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAuthority4(int settlementNo) {
        final int limit = 10;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinLimit2(int settlementNo) {
        final int limit = 1000;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity6(int settlementNo) {
        final int limit = 250;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinCapacity7(int settlementNo) {
        final int limit = 20000;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

    /**
     * Emea storage settlement screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaStorageSettlementWithinAuthority5(int settlementNo) {
        final int limit = 250;
        if (settlementNo < 0) {
            return false;
        }
        return settlementNo <= limit;
    }

}
