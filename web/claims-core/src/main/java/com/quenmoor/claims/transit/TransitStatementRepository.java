/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitStatementRepository - generated from the policy administration domain model; maintained by hand since 1995-05-18.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses transit statement for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-10-18
 */
@Repository
public class TransitStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitStatement> MAPPER = (rs, row) -> {
        TransitStatement entity = new TransitStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public TransitStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<TransitStatement> findByVesselName(String vesselName) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitStatement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitStatement> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitStatement> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitStatement> findByPerilCode(String perilCode) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitStatement> findByContainerCount(int containerCount) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitStatement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitStatement> findByStatusCode(String statusCode) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitStatement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitStatement> findByVesselName2(String vesselName) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<TransitStatement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitStatement> findByPerilCode2(String perilCode) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitStatement> findByCountryCode(String countryCode) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitStatement> findByContainerCount2(int containerCount) {
        String sql = "SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM QNM.TRANSIT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
