/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitIncidentRepository - generated from the policy administration domain model; maintained by hand since 2006-07-16.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens transit incident when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2016-09-08
 */
@Repository
public class TransitIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitIncident> MAPPER = (rs, row) -> {
        TransitIncident entity = new TransitIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public TransitIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitIncident> findByStatusCode(String statusCode) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitIncident> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitIncident> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitIncident> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitIncident> findByContainerCount(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByStatusCode2(String statusCode) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitIncident> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitIncident> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitIncident> findByVesselName(String vesselName) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitIncident> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitIncident> findByStatusCode3(String statusCode) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitIncident> findByTransitRef(String transitRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitIncident> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<TransitIncident> findByStatusCode4(String statusCode) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitIncident> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitIncident> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitIncident> findByPriority(int priority) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitIncident> findByContactEmail(String contactEmail) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitIncident> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitIncident> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitIncident> findByVesselName2(String vesselName) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitIncident> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitIncident> findByStatusCode5(String statusCode) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitIncident> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitIncident> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitIncident> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitIncident> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitIncident> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitIncident> findByStatusCode6(String statusCode) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitIncident> findByTransitRef2(String transitRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitIncident> findByContainerCount2(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByContainerCount3(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByVesselName3(String vesselName) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitIncident> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitIncident> findByContainerCount4(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitIncident> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitIncident> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitIncident> findByContainerCount5(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitIncident> findByTransitRef3(String transitRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitIncident> findByContainerCount6(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByContainerCount7(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitIncident> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitIncident> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitIncident> findByVesselName4(String vesselName) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitIncident> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<TransitIncident> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitIncident> findByVesselName5(String vesselName) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitIncident> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitIncident> findByPriority2(int priority) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitIncident> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<TransitIncident> findByTransitRef4(String transitRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitIncident> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitIncident> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitIncident> findByTransitRef5(String transitRef) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitIncident> findByContainerCount8(int containerCount) {
        String sql = "SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM QNM.TRANSIT_INCIDENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
