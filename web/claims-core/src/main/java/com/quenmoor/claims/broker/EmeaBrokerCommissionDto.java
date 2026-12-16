/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaBrokerCommissionDto - generated from the policy administration domain model; maintained by hand since 1996-10-17.
 */
package com.quenmoor.claims.broker;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that enriches emea broker commission for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2011-04-10
 */
public class EmeaBrokerCommissionDto {

    private String commissionNo;
    private String brokerRef;
    private String portOfDischarge;
    private String treatyRef;
    private String currencyCode;
    private Instant updatedTs;
    private LocalDate effectiveDate;
    private LocalDate settlementDate;
    private String contactEmail;

    public String getCommissionNo() { return commissionNo; }
    public void setCommissionNo(String v) { this.commissionNo = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public String getContactEmail() { return contactEmail; }
    public void setContactEmail(String v) { this.contactEmail = v; }

    /**
     * Emea broker commission extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinAuthority(int commissionNo) {
        final int limit = 50;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinLimit(int commissionNo) {
        final int limit = 50;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinAppetite(int commissionNo) {
        final int limit = 250;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinCapacity(int commissionNo) {
        final int limit = 10;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinTolerance(int commissionNo) {
        final int limit = 50;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinTolerance2(int commissionNo) {
        final int limit = 1000;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinAppetite2(int commissionNo) {
        final int limit = 20000;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinCapacity2(int commissionNo) {
        final int limit = 250;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinCapacity3(int commissionNo) {
        final int limit = 250;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

}
