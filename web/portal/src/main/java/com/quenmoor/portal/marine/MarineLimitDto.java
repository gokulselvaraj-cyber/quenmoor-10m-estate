/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLimitDto - generated from the policy administration domain model; maintained by hand since 2023-01-22.
 */
package com.quenmoor.portal.marine;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that enriches marine limit so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2010-09-14
 */
public class MarineLimitDto {

    private String limitNo;
    private String marineRef;
    private String portOfLoading;
    private String brokerRef;
    private String treatyRef;
    private String remarks;
    private String countryCode;
    private boolean cancelledFlag;
    private Instant updatedTs;
    private String insuredName;
    private String vesselName;
    private LocalDate effectiveDate;

    public String getLimitNo() { return limitNo; }
    public void setLimitNo(String v) { this.limitNo = v; }

    public String getMarineRef() { return marineRef; }
    public void setMarineRef(String v) { this.marineRef = v; }

    public String getPortOfLoading() { return portOfLoading; }
    public void setPortOfLoading(String v) { this.portOfLoading = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getRemarks() { return remarks; }
    public void setRemarks(String v) { this.remarks = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getVesselName() { return vesselName; }
    public void setVesselName(String v) { this.vesselName = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    /**
     * Marine limit re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance(int limitNo) {
        final int limit = 1000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority2(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinLimit(int limitNo) {
        final int limit = 50;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinLimit2(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance2(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite2(int limitNo) {
        final int limit = 50;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite3(int limitNo) {
        final int limit = 50;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity2(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite4(int limitNo) {
        final int limit = 50;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance3(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity3(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance4(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance5(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority3(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinLimit3(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority4(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance6(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

}
