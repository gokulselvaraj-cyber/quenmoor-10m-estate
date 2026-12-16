/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceIncidentRepository - generated from the policy administration domain model; maintained by hand since 2020-10-18.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance incident ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1994-05-01
 */
@Repository
public class ReinsuranceIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceIncident> MAPPER = (rs, row) -> {
        ReinsuranceIncident entity = new ReinsuranceIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public ReinsuranceIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceIncident> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceIncident> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceIncident> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceIncident> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceIncident> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceIncident> findByPriority(int priority) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceIncident> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceIncident> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceIncident> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceIncident> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceIncident> findByStatusCode(String statusCode) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceIncident> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceIncident> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByPriority2(int priority) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceIncident> findByIncidentNo4(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceIncident> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceIncident> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceIncident> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceIncident> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceIncident> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceIncident> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceIncident> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceIncident> findByIncidentNo5(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByIncidentNo6(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByVesselName(String vesselName) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceIncident> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceIncident> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceIncident> findByIncidentNo7(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<ReinsuranceIncident> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceIncident> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceIncident> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceIncident> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceIncident> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceIncident> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceIncident> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceIncident> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceIncident> findByVesselName2(String vesselName) {
        String sql = "SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM QNM.REINSURANCE_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
