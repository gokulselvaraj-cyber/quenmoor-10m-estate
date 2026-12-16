/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaTransitSurveyor - generated from the policy administration domain model; maintained by hand since 2018-01-10.
 */
package com.quenmoor.portal.transit;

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
 * Component that enriches emea transit surveyor ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2007-02-03
 */
@Entity
@Table(name = "EMEA_TRANSIT_SURVEYOR", schema = "QNM")
public class EmeaTransitSurveyor {

    @Id
    @Column(name = "SURVEYOR_NO", length = 12)
    private String surveyorNo;

    @Column(name = "TRANSIT_REF", length = 12)
    private String transitRef;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    protected EmeaTransitSurveyor() {
        // required by the persistence provider
    }

    public String getSurveyorNo() {
        return surveyorNo;
    }

    public void setSurveyorNo(String surveyorNo) {
        this.surveyorNo = surveyorNo;
    }

    public String getTransitRef() {
        return transitRef;
    }

    public void setTransitRef(String transitRef) {
        this.transitRef = transitRef;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

}
