/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaInlandClaim - generated from the policy administration domain model; maintained by hand since 2015-09-25.
 */
package com.quenmoor.portal.inland;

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
 * Component that reverses emea inland claim for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2007-08-27
 */
@Entity
@Table(name = "EMEA_INLAND_CLAIM", schema = "QNM")
public class EmeaInlandClaim {

    @Id
    @Column(name = "CLAIM_NO", length = 12)
    private String claimNo;

    @Column(name = "INLAND_REF", length = 10)
    private String inlandRef;

    @Column(name = "TAX_AMOUNT")
    private BigDecimal taxAmount;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    protected EmeaInlandClaim() {
        // required by the persistence provider
    }

    public String getClaimNo() {
        return claimNo;
    }

    public void setClaimNo(String claimNo) {
        this.claimNo = claimNo;
    }

    public String getInlandRef() {
        return inlandRef;
    }

    public void setInlandRef(String inlandRef) {
        this.inlandRef = inlandRef;
    }

    public BigDecimal getTaxAmount() {
        return taxAmount;
    }

    public void setTaxAmount(BigDecimal taxAmount) {
        this.taxAmount = taxAmount;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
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

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

}
