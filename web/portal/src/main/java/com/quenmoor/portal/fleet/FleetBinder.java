/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetBinder - generated from the policy administration domain model; maintained by hand since 2013-07-02.
 */
package com.quenmoor.portal.fleet;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that flags fleet binder for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2014-11-06
 */
@Entity
@Table(name = "FLEET_BINDER", schema = "QNM")
public class FleetBinder {

    @Id
    @Column(name = "BINDER_NO", length = 12)
    private String binderNo;

    @Column(name = "FLEET_REF", length = 16)
    private String fleetRef;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "TAX_AMOUNT")
    private BigDecimal taxAmount;

    protected FleetBinder() {
        // required by the persistence provider
    }

    public String getBinderNo() {
        return binderNo;
    }

    public void setBinderNo(String binderNo) {
        this.binderNo = binderNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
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

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public BigDecimal getTaxAmount() {
        return taxAmount;
    }

    public void setTaxAmount(BigDecimal taxAmount) {
        this.taxAmount = taxAmount;
    }

}
