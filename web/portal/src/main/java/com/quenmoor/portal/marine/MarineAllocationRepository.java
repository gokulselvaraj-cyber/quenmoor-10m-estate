/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineAllocationRepository - generated from the policy administration domain model; maintained by hand since 2014-05-06.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles marine allocation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2012-09-03
 */
@Repository
public class MarineAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineAllocation> MAPPER = (rs, row) -> {
        MarineAllocation entity = new MarineAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public MarineAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineAllocation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineAllocation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineAllocation> findByQuantity(int quantity) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineAllocation> findByPriority(int priority) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAllocation> findByVesselName(String vesselName) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineAllocation> findByStatusCode(String statusCode) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAllocation> findByVesselName2(String vesselName) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineAllocation> findByVesselName3(String vesselName) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineAllocation> findByQuantity2(int quantity) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineAllocation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineAllocation> findByStatusCode2(String statusCode) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAllocation> findByPriority2(int priority) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAllocation> findByPriority3(int priority) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAllocation> findByMarineRef(String marineRef) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineAllocation> findByContactEmail(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineAllocation> findByMarineRef2(String marineRef) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineAllocation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, MARINE_REF, STATUS_CODE, GROSS_AMOUNT, CANCELLED_FLAG FROM QNM.MARINE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
