/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetQuoteRepository - generated from the policy administration domain model; maintained by hand since 2023-03-16.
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
 * Component that allocates fleet quote before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2012-01-27
 */
@Repository
public class FleetQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetQuote> MAPPER = (rs, row) -> {
        FleetQuote entity = new FleetQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public FleetQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetQuote> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetQuote> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetQuote> findByFleetRef(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByFleetRef2(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByFleetRef3(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetQuote> findByFleetRef4(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetQuote> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetQuote> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetQuote> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetQuote> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetQuote> findByFleetRef5(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByLineCount(int lineCount) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetQuote> findByFleetRef6(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetQuote> findByLineCount2(int lineCount) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetQuote> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetQuote> findByQuoteNo4(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetQuote> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetQuote> findByQuoteNo5(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetQuote> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetQuote> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetQuote> findByQuoteNo6(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByQuoteNo7(String quoteNo) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<FleetQuote> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetQuote> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetQuote> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetQuote> findByFleetRef7(String fleetRef) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetQuote> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetQuote> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetQuote> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM QNM.FLEET_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
