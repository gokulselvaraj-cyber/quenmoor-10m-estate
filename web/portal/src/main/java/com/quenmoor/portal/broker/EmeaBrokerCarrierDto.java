/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaBrokerCarrierDto - generated from the policy administration domain model; maintained by hand since 1995-11-27.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts emea broker carrier for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2018-01-16
 */
public class EmeaBrokerCarrierDto {

    private String carrierNo;
    private String brokerRef;
    private String countryCode;
    private String contactEmail;
    private BigDecimal taxAmount;
    private boolean approvedFlag;
    private String portOfLoading;
    private LocalDate settlementDate;
    private BigDecimal grossAmount;
    private String surveyorRef;
    private LocalDate effectiveDate;
    private String insuredName;

    public String getCarrierNo() { return carrierNo; }
    public void setCarrierNo(String v) { this.carrierNo = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public String getContactEmail() { return contactEmail; }
    public void setContactEmail(String v) { this.contactEmail = v; }

    public BigDecimal getTaxAmount() { return taxAmount; }
    public void setTaxAmount(BigDecimal v) { this.taxAmount = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public String getPortOfLoading() { return portOfLoading; }
    public void setPortOfLoading(String v) { this.portOfLoading = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public BigDecimal getGrossAmount() { return grossAmount; }
    public void setGrossAmount(BigDecimal v) { this.grossAmount = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    /**
     * Emea broker carrier extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinCapacity(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAuthority2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAuthority3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinTolerance3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAuthority4(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinAuthority5(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea broker carrier re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCarrierWithinTolerance4(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
