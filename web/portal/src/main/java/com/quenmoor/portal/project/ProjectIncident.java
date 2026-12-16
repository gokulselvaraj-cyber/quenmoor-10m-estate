/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectIncident - generated from the policy administration domain model; maintained by hand since 2016-11-24.
 */
package com.quenmoor.portal.project;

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
 * Component that allocates project incident before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2019-08-09
 */
@Entity
@Table(name = "PROJECT_INCIDENT", schema = "QNM")
public class ProjectIncident {

    @Id
    @Column(name = "INCIDENT_NO", length = 12)
    private String incidentNo;

    @Column(name = "PROJECT_REF", length = 16)
    private String projectRef;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    protected ProjectIncident() {
        // required by the persistence provider
    }

    public String getIncidentNo() {
        return incidentNo;
    }

    public void setIncidentNo(String incidentNo) {
        this.incidentNo = incidentNo;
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

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

}
