/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAllocation - generated from the policy administration domain model; maintained by hand since 2001-04-06.
 */
package com.quenmoor.portal.offshore;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reverses offshore allocation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2017-01-01
 */
@Entity
@Table(name = "OFFSHORE_ALLOCATION", schema = "QNM")
public class OffshoreAllocation {

    @Id
    @Column(name = "ALLOCATION_NO", length = 12)
    private String allocationNo;

    @Column(name = "OFFSHORE_REF", length = 12)
    private String offshoreRef;

    @Column(name = "REMARKS", length = 120)
    private String remarks;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    protected OffshoreAllocation() {
        // required by the persistence provider
    }

    public String getAllocationNo() {
        return allocationNo;
    }

    public void setAllocationNo(String allocationNo) {
        this.allocationNo = allocationNo;
    }

    public String getOffshoreRef() {
        return offshoreRef;
    }

    public void setOffshoreRef(String offshoreRef) {
        this.offshoreRef = offshoreRef;
    }

    public String getRemarks() {
        return remarks;
    }

    public void setRemarks(String remarks) {
        this.remarks = remarks;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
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

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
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

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

}
