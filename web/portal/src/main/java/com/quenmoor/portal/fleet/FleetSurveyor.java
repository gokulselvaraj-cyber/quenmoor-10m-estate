/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSurveyor - generated from the policy administration domain model; maintained by hand since 2004-04-07.
 */
package com.quenmoor.portal.fleet;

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
 * Component that validates fleet surveyor so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2000-02-01
 */
@Entity
@Table(name = "FLEET_SURVEYOR", schema = "QNM")
public class FleetSurveyor {

    @Id
    @Column(name = "SURVEYOR_NO", length = 12)
    private String surveyorNo;

    @Column(name = "FLEET_REF", length = 12)
    private String fleetRef;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    protected FleetSurveyor() {
        // required by the persistence provider
    }

    public String getSurveyorNo() {
        return surveyorNo;
    }

    public void setSurveyorNo(String surveyorNo) {
        this.surveyorNo = surveyorNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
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

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    /**
     * Fleet surveyor screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSurveyorWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
