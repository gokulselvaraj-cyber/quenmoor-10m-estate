/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaFleetAdjuster - generated from the policy administration domain model; maintained by hand since 2018-08-23.
 */
package com.quenmoor.portal.fleet;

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
 * Component that flags emea fleet adjuster for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2021-03-12
 */
@Entity
@Table(name = "EMEA_FLEET_ADJUSTER", schema = "QNM")
public class EmeaFleetAdjuster {

    @Id
    @Column(name = "ADJUSTER_NO", length = 12)
    private String adjusterNo;

    @Column(name = "FLEET_REF", length = 10)
    private String fleetRef;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "QUANTITY")
    private int quantity;

    protected EmeaFleetAdjuster() {
        // required by the persistence provider
    }

    public String getAdjusterNo() {
        return adjusterNo;
    }

    public void setAdjusterNo(String adjusterNo) {
        this.adjusterNo = adjusterNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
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

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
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

    /**
     * Emea fleet adjuster screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaFleetAdjusterWithinTolerance(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
