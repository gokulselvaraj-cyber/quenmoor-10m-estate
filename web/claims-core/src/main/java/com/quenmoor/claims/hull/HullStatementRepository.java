/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullStatementRepository - generated from the policy administration domain model; maintained by hand since 2020-02-08.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts hull statement when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2019-08-04
 */
@Repository
public class HullStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullStatement> MAPPER = (rs, row) -> {
        HullStatement entity = new HullStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public HullStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullStatement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullStatement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullStatement> findByHullRef(String hullRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullStatement> findByCreatedBy(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullStatement> findByCountryCode(String countryCode) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<HullStatement> findByCreatedBy2(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullStatement> findByCreatedBy3(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByCountryCode2(String countryCode) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullStatement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullStatement> findByCountryCode3(String countryCode) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullStatement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullStatement> findByCargoClass(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullStatement> findByCreatedBy4(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByCreatedBy5(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<HullStatement> findByCreatedBy6(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullStatement> findByVesselName(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullStatement> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullStatement> findByCreatedBy7(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByVesselName2(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullStatement> findByCreatedBy8(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullStatement> findByHullRef2(String hullRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullStatement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullStatement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullStatement> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullStatement> findByCreatedBy9(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByStatementNo3(String statementNo) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<HullStatement> findByVesselName3(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByVesselName4(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullStatement> findByCreatedBy10(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByHullRef3(String hullRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullStatement> findByHullRef4(String hullRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullStatement> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullStatement> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullStatement> findByCargoClass3(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullStatement> findByHullRef5(String hullRef) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullStatement> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullStatement> findByVesselName5(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByCargoClass4(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullStatement> findByCountryCode4(String countryCode) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullStatement> findByStatementNo4(String statementNo) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<HullStatement> findByCargoClass5(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullStatement> findByVesselName6(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullStatement> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullStatement> findByVesselName7(String vesselName) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullStatement> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullStatement> findByCreatedBy11(String createdBy) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullStatement> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullStatement> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullStatement> findByCountryCode5(String countryCode) {
        String sql = "SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.HULL_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

}
