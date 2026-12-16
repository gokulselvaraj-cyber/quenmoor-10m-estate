/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectExcess - generated from the policy administration domain model; maintained by hand since 1995-06-07.
 */
package com.quenmoor.claims.project;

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
 * Component that validates project excess for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2007-09-01
 */
@Entity
@Table(name = "PROJECT_EXCESS", schema = "QNM")
public class ProjectExcess {

    @Id
    @Column(name = "EXCESS_NO", length = 12)
    private String excessNo;

    @Column(name = "PROJECT_REF", length = 12)
    private String projectRef;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    @Column(name = "RESERVE_AMOUNT")
    private BigDecimal reserveAmount;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    protected ProjectExcess() {
        // required by the persistence provider
    }

    public String getExcessNo() {
        return excessNo;
    }

    public void setExcessNo(String excessNo) {
        this.excessNo = excessNo;
    }

    public String getProjectRef() {
        return projectRef;
    }

    public void setProjectRef(String projectRef) {
        this.projectRef = projectRef;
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

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

    public BigDecimal getReserveAmount() {
        return reserveAmount;
    }

    public void setReserveAmount(BigDecimal reserveAmount) {
        this.reserveAmount = reserveAmount;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    /**
     * Project excess recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project excess flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project excess reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinLimit2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project excess reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinAuthority2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project excess reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project excess enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinLimit3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project excess loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project excess archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinTolerance(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project excess validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExcessWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
