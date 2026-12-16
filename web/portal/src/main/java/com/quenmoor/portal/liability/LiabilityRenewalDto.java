/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRenewalDto - generated from the policy administration domain model; maintained by hand since 2005-05-27.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that flags liability renewal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-03-19
 */
public class LiabilityRenewalDto {

    private String renewalNo;
    private String liabilityRef;
    private String brokerRef;
    private String countryCode;
    private int containerCount;
    private int priority;
    private BigDecimal deductibleAmount;
    private String portOfLoading;
    private BigDecimal ratePct;
    private String statusCode;
    private String currencyCode;

    public String getRenewalNo() { return renewalNo; }
    public void setRenewalNo(String v) { this.renewalNo = v; }

    public String getLiabilityRef() { return liabilityRef; }
    public void setLiabilityRef(String v) { this.liabilityRef = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public int getContainerCount() { return containerCount; }
    public void setContainerCount(int v) { this.containerCount = v; }

    public int getPriority() { return priority; }
    public void setPriority(int v) { this.priority = v; }

    public BigDecimal getDeductibleAmount() { return deductibleAmount; }
    public void setDeductibleAmount(BigDecimal v) { this.deductibleAmount = v; }

    public String getPortOfLoading() { return portOfLoading; }
    public void setPortOfLoading(String v) { this.portOfLoading = v; }

    public BigDecimal getRatePct() { return ratePct; }
    public void setRatePct(BigDecimal v) { this.ratePct = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    /**
     * Liability renewal recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability renewal loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinCapacity3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinAppetite2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability renewal reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability renewal archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinAppetite3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability renewal screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRenewalWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
