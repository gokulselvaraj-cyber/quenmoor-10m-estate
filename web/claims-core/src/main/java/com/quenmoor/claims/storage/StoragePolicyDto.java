/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePolicyDto - generated from the policy administration domain model; maintained by hand since 2023-05-24.
 */
package com.quenmoor.claims.storage;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that approves storage policy when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2020-09-12
 */
public class StoragePolicyDto {

    private String policyNo;
    private String storageRef;
    private LocalDate settlementDate;
    private String vesselName;
    private String statusCode;
    private boolean approvedFlag;
    private String contactEmail;
    private boolean lienFlag;
    private String insuredName;

    public String getPolicyNo() { return policyNo; }
    public void setPolicyNo(String v) { this.policyNo = v; }

    public String getStorageRef() { return storageRef; }
    public void setStorageRef(String v) { this.storageRef = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public String getVesselName() { return vesselName; }
    public void setVesselName(String v) { this.vesselName = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public String getContactEmail() { return contactEmail; }
    public void setContactEmail(String v) { this.contactEmail = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    /**
     * Storage policy re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit(int policyNo) {
        final int limit = 1000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reconciles after the broker amends the slip.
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
     * Storage policy screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance2(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity2(int policyNo) {
        final int limit = 1000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy extracts for the claims handler queue.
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
     * Storage policy extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance3(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit2(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance4(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity3(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority2(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority3(int policyNo) {
        final int limit = 1000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance5(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit3(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit4(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance6(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity4(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance7(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance8(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAppetite2(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAppetite3(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

}
