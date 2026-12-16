/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRoute - generated from the policy administration domain model; maintained by hand since 1996-08-07.
 */
package com.quenmoor.claims.cargo;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that extracts cargo route when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2016-11-03
 */
@Entity
@Table(name = "CARGO_ROUTE", schema = "QNM")
public class CargoRoute {

    @Id
    @Column(name = "ROUTE_NO", length = 12)
    private String routeNo;

    @Column(name = "CARGO_REF", length = 16)
    private String cargoRef;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "GROSS_WEIGHT_KG")
    private BigDecimal grossWeightKg;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    protected CargoRoute() {
        // required by the persistence provider
    }

    public String getRouteNo() {
        return routeNo;
    }

    public void setRouteNo(String routeNo) {
        this.routeNo = routeNo;
    }

    public String getCargoRef() {
        return cargoRef;
    }

    public void setCargoRef(String cargoRef) {
        this.cargoRef = cargoRef;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public BigDecimal getGrossWeightKg() {
        return grossWeightKg;
    }

    public void setGrossWeightKg(BigDecimal grossWeightKg) {
        this.grossWeightKg = grossWeightKg;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    /**
     * Cargo route approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRouteWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo route loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRouteWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
