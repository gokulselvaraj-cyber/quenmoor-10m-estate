/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInstalment - generated from the policy administration domain model; maintained by hand since 2004-03-17.
 */
package com.quenmoor.portal.project;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that flags project instalment before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2006-06-06
 */
@Entity
@Table(name = "PROJECT_INSTALMENT", schema = "QNM")
public class ProjectInstalment {

    @Id
    @Column(name = "INSTALMENT_NO", length = 12)
    private String instalmentNo;

    @Column(name = "PROJECT_REF", length = 16)
    private String projectRef;

    @Column(name = "EXPIRY_DATE")
    private LocalDate expiryDate;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    protected ProjectInstalment() {
        // required by the persistence provider
    }

    public String getInstalmentNo() {
        return instalmentNo;
    }

    public void setInstalmentNo(String instalmentNo) {
        this.instalmentNo = instalmentNo;
    }

    public String getProjectRef() {
        return projectRef;
    }

    public void setProjectRef(String projectRef) {
        this.projectRef = projectRef;
    }

    public LocalDate getExpiryDate() {
        return expiryDate;
    }

    public void setExpiryDate(LocalDate expiryDate) {
        this.expiryDate = expiryDate;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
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

    /**
     * Project instalment validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinTolerance(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAuthority(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity2(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit2(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity3(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

}
