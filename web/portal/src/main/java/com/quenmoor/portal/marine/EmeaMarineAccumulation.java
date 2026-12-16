/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaMarineAccumulation - generated from the policy administration domain model; maintained by hand since 1994-02-06.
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
 * Component that screens emea marine accumulation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2013-11-03
 */
@Entity
@Table(name = "EMEA_MARINE_ACCUMULATION", schema = "QNM")
public class EmeaMarineAccumulation {

    @Id
    @Column(name = "ACCUMULATION_NO", length = 12)
    private String accumulationNo;

    @Column(name = "MARINE_REF", length = 12)
    private String marineRef;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "TAX_AMOUNT")
    private BigDecimal taxAmount;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    protected EmeaMarineAccumulation() {
        // required by the persistence provider
    }

    public String getAccumulationNo() {
        return accumulationNo;
    }

    public void setAccumulationNo(String accumulationNo) {
        this.accumulationNo = accumulationNo;
    }

    public String getMarineRef() {
        return marineRef;
    }

    public void setMarineRef(String marineRef) {
        this.marineRef = marineRef;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public BigDecimal getTaxAmount() {
        return taxAmount;
    }

    public void setTaxAmount(BigDecimal taxAmount) {
        this.taxAmount = taxAmount;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    /**
     * Emea marine accumulation recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineAccumulationWithinAppetite(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea marine accumulation flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineAccumulationWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
