/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaMarineRetrocession - generated from the policy administration domain model; maintained by hand since 2004-11-13.
 */
package com.quenmoor.portal.marine;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that validates emea marine retrocession when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2010-06-23
 */
@Entity
@Table(name = "EMEA_MARINE_RETROCESSION", schema = "QNM")
public class EmeaMarineRetrocession {

    @Id
    @Column(name = "RETROCESSION_NO", length = 12)
    private String retrocessionNo;

    @Column(name = "MARINE_REF", length = 10)
    private String marineRef;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    protected EmeaMarineRetrocession() {
        // required by the persistence provider
    }

    public String getRetrocessionNo() {
        return retrocessionNo;
    }

    public void setRetrocessionNo(String retrocessionNo) {
        this.retrocessionNo = retrocessionNo;
    }

    public String getMarineRef() {
        return marineRef;
    }

    public void setMarineRef(String marineRef) {
        this.marineRef = marineRef;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public BigDecimal getRatePct() {
        return ratePct;
    }

    public void setRatePct(BigDecimal ratePct) {
        this.ratePct = ratePct;
    }

}
