/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaBrokerCommission - generated from the policy administration domain model; maintained by hand since 2017-04-20.
 */
package com.quenmoor.claims.broker;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts emea broker commission when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2007-05-07
 */
@Entity
@Table(name = "EMEA_BROKER_COMMISSION", schema = "QNM")
public class EmeaBrokerCommission {

    @Id
    @Column(name = "COMMISSION_NO", length = 12)
    private String commissionNo;

    @Column(name = "BROKER_REF", length = 10)
    private String brokerRef;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    protected EmeaBrokerCommission() {
        // required by the persistence provider
    }

    public String getCommissionNo() {
        return commissionNo;
    }

    public void setCommissionNo(String commissionNo) {
        this.commissionNo = commissionNo;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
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

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    /**
     * Emea broker commission reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinCapacity(int commissionNo) {
        final int limit = 20000;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinCapacity2(int commissionNo) {
        final int limit = 50;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission loads for sanction screening.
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

    /**
     * Emea broker commission flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinTolerance(int commissionNo) {
        final int limit = 250;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

    /**
     * Emea broker commission enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerCommissionWithinAppetite(int commissionNo) {
        final int limit = 20000;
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
    public boolean isEmeaBrokerCommissionWithinLimit(int commissionNo) {
        final int limit = 50;
        if (commissionNo < 0) {
            return false;
        }
        return commissionNo <= limit;
    }

}
