/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaProjectSlip - generated from the policy administration domain model; maintained by hand since 2014-09-18.
 */
package com.quenmoor.portal.project;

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
 * Component that recalculates emea project slip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-05-01
 */
@Entity
@Table(name = "EMEA_PROJECT_SLIP", schema = "QNM")
public class EmeaProjectSlip {

    @Id
    @Column(name = "SLIP_NO", length = 12)
    private String slipNo;

    @Column(name = "PROJECT_REF", length = 12)
    private String projectRef;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    protected EmeaProjectSlip() {
        // required by the persistence provider
    }

    public String getSlipNo() {
        return slipNo;
    }

    public void setSlipNo(String slipNo) {
        this.slipNo = slipNo;
    }

    public String getProjectRef() {
        return projectRef;
    }

    public void setProjectRef(String projectRef) {
        this.projectRef = projectRef;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    /**
     * Emea project slip recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSlipWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project slip re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSlipWithinLimit(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea project slip screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSlipWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project slip recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSlipWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
