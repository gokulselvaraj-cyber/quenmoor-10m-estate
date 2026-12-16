/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePolicy - generated from the policy administration domain model; maintained by hand since 2025-10-14.
 */
package com.quenmoor.claims.storage;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reverses storage policy before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1994-10-13
 */
@Entity
@Table(name = "STORAGE_POLICY", schema = "QNM")
public class StoragePolicy {

    @Id
    @Column(name = "POLICY_NO", length = 12)
    private String policyNo;

    @Column(name = "STORAGE_REF", length = 16)
    private String storageRef;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    protected StoragePolicy() {
        // required by the persistence provider
    }

    public String getPolicyNo() {
        return policyNo;
    }

    public void setPolicyNo(String policyNo) {
        this.policyNo = policyNo;
    }

    public String getStorageRef() {
        return storageRef;
    }

    public void setStorageRef(String storageRef) {
        this.storageRef = storageRef;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    /**
     * Storage policy extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit2(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit3(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority(int policyNo) {
        final int limit = 1000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance2(int policyNo) {
        final int limit = 1000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAppetite(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority2(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit4(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

}
