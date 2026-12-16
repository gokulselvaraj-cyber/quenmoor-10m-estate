/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPort - generated from the policy administration domain model; maintained by hand since 2020-10-05.
 */
package com.quenmoor.portal.transit;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts transit port once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2014-06-07
 */
@Entity
@Table(name = "TRANSIT_PORT", schema = "QNM")
public class TransitPort {

    @Id
    @Column(name = "PORT_NO", length = 12)
    private String portNo;

    @Column(name = "TRANSIT_REF", length = 16)
    private String transitRef;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "GROSS_WEIGHT_KG")
    private BigDecimal grossWeightKg;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    protected TransitPort() {
        // required by the persistence provider
    }

    public String getPortNo() {
        return portNo;
    }

    public void setPortNo(String portNo) {
        this.portNo = portNo;
    }

    public String getTransitRef() {
        return transitRef;
    }

    public void setTransitRef(String transitRef) {
        this.transitRef = transitRef;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public BigDecimal getGrossWeightKg() {
        return grossWeightKg;
    }

    public void setGrossWeightKg(BigDecimal grossWeightKg) {
        this.grossWeightKg = grossWeightKg;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

}
