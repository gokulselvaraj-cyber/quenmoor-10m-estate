/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectIncidentRepository - generated from the policy administration domain model; maintained by hand since 2000-03-25.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives project incident for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2018-01-21
 */
@Repository
public class ProjectIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectIncident> MAPPER = (rs, row) -> {
        ProjectIncident entity = new ProjectIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public ProjectIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectIncident> findByProjectRef(String projectRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectIncident> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectIncident> findByPerilCode(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ProjectIncident> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectIncident> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectIncident> findByPerilCode2(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ProjectIncident> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectIncident> findByProjectRef2(String projectRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectIncident> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectIncident> findByPerilCode3(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectIncident> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectIncident> findByPerilCode4(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByLineCount(int lineCount) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectIncident> findByPriority(int priority) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectIncident> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectIncident> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectIncident> findByPerilCode5(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectIncident> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectIncident> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectIncident> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectIncident> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectIncident> findByPerilCode6(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectIncident> findByContainerCount(int containerCount) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ProjectIncident> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectIncident> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectIncident> findByIncidentNo4(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ProjectIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectIncident> findByProjectRef3(String projectRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectIncident> findByPerilCode7(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByIncidentNo5(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ProjectIncident> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectIncident> findByContainerCount2(int containerCount) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectIncident> findByVesselName(String vesselName) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectIncident> findByPriority2(int priority) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectIncident> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectIncident> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectIncident> findByProjectRef4(String projectRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectIncident> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectIncident> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectIncident> findByContainerCount3(int containerCount) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectIncident> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectIncident> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectIncident> findByProjectRef5(String projectRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectIncident> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectIncident> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectIncident> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectIncident> findByPerilCode8(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectIncident> findByIncidentNo6(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ProjectIncident> findByProjectRef6(String projectRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectIncident> findByLineCount2(int lineCount) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectIncident> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectIncident> findByPerilCode9(String perilCode) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectIncident> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM QNM.PROJECT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
