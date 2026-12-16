/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSlipRepository - generated from the policy administration domain model; maintained by hand since 2012-03-03.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads fleet slip before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2000-04-08
 */
@Repository
public class FleetSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetSlip> MAPPER = (rs, row) -> {
        FleetSlip entity = new FleetSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public FleetSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetSlip> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSlip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSlip> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<FleetSlip> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<FleetSlip> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSlip> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<FleetSlip> findBySlipNo4(String slipNo) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<FleetSlip> findByFleetRef(String fleetRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSlip> findByContactEmail(String contactEmail) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSlip> findByCargoClass(String cargoClass) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetSlip> findByContainerCount(int containerCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSlip> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetSlip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSlip> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetSlip> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSlip> findBySlipNo5(String slipNo) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<FleetSlip> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSlip> findByContainerCount2(int containerCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSlip> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetSlip> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSlip> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetSlip> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSlip> findByContainerCount3(int containerCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSlip> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSlip> findBySlipNo6(String slipNo) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<FleetSlip> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetSlip> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetSlip> findByLineCount(int lineCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetSlip> findByFleetRef2(String fleetRef) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSlip> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetSlip> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSlip> findByContainerCount4(int containerCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSlip> findByContactEmail5(String contactEmail) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetSlip> findByContainerCount5(int containerCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetSlip> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSlip> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSlip> findByLineCount2(int lineCount) {
        String sql = "SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM QNM.FLEET_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
