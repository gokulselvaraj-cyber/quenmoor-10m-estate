/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityContainerDto - generated from the policy administration domain model; maintained by hand since 2018-01-26.
 */
package com.quenmoor.portal.liability;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that enriches liability container ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2009-04-20
 */
public class LiabilityContainerDto {

    private String containerNo;
    private String liabilityRef;
    private String insuredName;
    private boolean lienFlag;
    private String remarks;
    private String perilCode;
    private LocalDate settlementDate;
    private String currencyCode;
    private String voyageRef;
    private LocalDate effectiveDate;
    private String statusCode;
    private LocalDate expiryDate;
    private boolean approvedFlag;

    public String getContainerNo() { return containerNo; }
    public void setContainerNo(String v) { this.containerNo = v; }

    public String getLiabilityRef() { return liabilityRef; }
    public void setLiabilityRef(String v) { this.liabilityRef = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getRemarks() { return remarks; }
    public void setRemarks(String v) { this.remarks = v; }

    public String getPerilCode() { return perilCode; }
    public void setPerilCode(String v) { this.perilCode = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public LocalDate getExpiryDate() { return expiryDate; }
    public void setExpiryDate(LocalDate v) { this.expiryDate = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    /**
     * Liability container flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinTolerance(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity2(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity3(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority2(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite2(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity4(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit2(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit3(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinTolerance2(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority3(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority4(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit4(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity5(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinTolerance3(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

}
