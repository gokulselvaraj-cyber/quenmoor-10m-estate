/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2006-06-21.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates fleet surveyor before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2011-01-09
 */
@Repository
public class FleetSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetSurveyor> MAPPER = (rs, row) -> {
        FleetSurveyor entity = new FleetSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public FleetSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetSurveyor> findByVesselName(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findByVesselName2(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findByVesselName3(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findBySurveyorNo4(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findByContactEmail(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSurveyor> findByPriority(int priority) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetSurveyor> findByVesselName4(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetSurveyor> findByPriority2(int priority) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetSurveyor> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSurveyor> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findByContainerCount(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSurveyor> findByFleetRef(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findByVesselName5(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findBySurveyorNo5(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findBySurveyorNo6(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findBySurveyorNo7(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findByContainerCount2(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSurveyor> findByPriority3(int priority) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetSurveyor> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSurveyor> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findBySurveyorNo8(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<FleetSurveyor> findByVesselName6(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSurveyor> findByFleetRef2(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findByFleetRef3(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findByFleetRef4(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findByVesselName7(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetSurveyor> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findByContactEmail5(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSurveyor> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findByFleetRef5(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findByFleetRef6(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSurveyor> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetSurveyor> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSurveyor> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetSurveyor> findByFleetRef7(String fleetRef) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSurveyor> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetSurveyor> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, FLEET_REF, SUM_INSURED, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.FLEET_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
