/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2010-06-21.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts fleet accumulation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2024-03-16
 */
@Repository
public class FleetAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetAccumulation> MAPPER = (rs, row) -> {
        FleetAccumulation entity = new FleetAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public FleetAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetAccumulation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetAccumulation> findByQuantity(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetAccumulation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetAccumulation> findByCountryCode(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAccumulation> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAccumulation> findByQuantity2(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetAccumulation> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAccumulation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAccumulation> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAccumulation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetAccumulation> findByCountryCode2(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetAccumulation> findByLineCount(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAccumulation> findByCountryCode3(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAccumulation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetAccumulation> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetAccumulation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetAccumulation> findByCountryCode4(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findByCountryCode5(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findByQuantity3(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetAccumulation> findByLineCount2(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAccumulation> findByPerilCode(String perilCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetAccumulation> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAccumulation> findByCountryCode6(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetAccumulation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAccumulation> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAccumulation> findByQuantity4(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetAccumulation> findByCountryCode7(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetAccumulation> findByQuantity5(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetAccumulation> findByQuantity6(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetAccumulation> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAccumulation> findByPerilCode2(String perilCode) {
        String sql = "SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM QNM.FLEET_ACCUMULATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
