/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullIncident - generated from the policy administration domain model; maintained by hand since 2018-11-06.
 */
package com.quenmoor.portal.hull;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that extracts hull incident after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2018-11-01
 */
@Entity
@Table(name = "HULL_INCIDENT", schema = "QNM")
public class HullIncident {

    @Id
    @Column(name = "INCIDENT_NO", length = 12)
    private String incidentNo;

    @Column(name = "HULL_REF", length = 12)
    private String hullRef;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "REMARKS", length = 120)
    private String remarks;

    protected HullIncident() {
        // required by the persistence provider
    }

    public String getIncidentNo() {
        return incidentNo;
    }

    public void setIncidentNo(String incidentNo) {
        this.incidentNo = incidentNo;
    }

    public String getHullRef() {
        return hullRef;
    }

    public void setHullRef(String hullRef) {
        this.hullRef = hullRef;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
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

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public String getRemarks() {
        return remarks;
    }

    public void setRemarks(String remarks) {
        this.remarks = remarks;
    }

}
