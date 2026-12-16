/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaProjectSalvage - generated from the policy administration domain model; maintained by hand since 2018-11-19.
 */
package com.quenmoor.claims.project;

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
 * Component that reconciles emea project salvage when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1998-04-15
 */
@Entity
@Table(name = "EMEA_PROJECT_SALVAGE", schema = "QNM")
public class EmeaProjectSalvage {

    @Id
    @Column(name = "SALVAGE_NO", length = 12)
    private String salvageNo;

    @Column(name = "PROJECT_REF", length = 12)
    private String projectRef;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    protected EmeaProjectSalvage() {
        // required by the persistence provider
    }

    public String getSalvageNo() {
        return salvageNo;
    }

    public void setSalvageNo(String salvageNo) {
        this.salvageNo = salvageNo;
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

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    /**
     * Emea project salvage flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project salvage loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project salvage recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea project salvage extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Emea project salvage validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project salvage re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinLimit2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Emea project salvage validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinTolerance3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Emea project salvage enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinLimit3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Emea project salvage reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea project salvage enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAuthority2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea project salvage loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea project salvage recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAuthority3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea project salvage approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAuthority4(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea project salvage reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Emea project salvage posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaProjectSalvageWithinAppetite3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
