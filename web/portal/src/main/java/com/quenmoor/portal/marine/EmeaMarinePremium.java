/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaMarinePremium - generated from the policy administration domain model; maintained by hand since 2019-10-26.
 */
package com.quenmoor.portal.marine;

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
 * Component that enriches emea marine premium after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2012-04-03
 */
@Entity
@Table(name = "EMEA_MARINE_PREMIUM", schema = "QNM")
public class EmeaMarinePremium {

    @Id
    @Column(name = "PREMIUM_NO", length = 12)
    private String premiumNo;

    @Column(name = "MARINE_REF", length = 16)
    private String marineRef;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "RESERVE_AMOUNT")
    private BigDecimal reserveAmount;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    protected EmeaMarinePremium() {
        // required by the persistence provider
    }

    public String getPremiumNo() {
        return premiumNo;
    }

    public void setPremiumNo(String premiumNo) {
        this.premiumNo = premiumNo;
    }

    public String getMarineRef() {
        return marineRef;
    }

    public void setMarineRef(String marineRef) {
        this.marineRef = marineRef;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public BigDecimal getReserveAmount() {
        return reserveAmount;
    }

    public void setReserveAmount(BigDecimal reserveAmount) {
        this.reserveAmount = reserveAmount;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public BigDecimal getRatePct() {
        return ratePct;
    }

    public void setRatePct(BigDecimal ratePct) {
        this.ratePct = ratePct;
    }

    /**
     * Emea marine premium re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarinePremiumWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea marine premium allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarinePremiumWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
