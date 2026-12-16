/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullExcessRepository - generated from the policy administration domain model; maintained by hand since 2009-01-20.
 */
package com.quenmoor.claims.hull;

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
 * Component that recalculates hull excess so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2021-04-19
 */
@Repository
public class HullExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullExcess> MAPPER = (rs, row) -> {
        HullExcess entity = new HullExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public HullExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullExcess> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullExcess> findByHullRef(String hullRef) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullExcess> findByCargoClass(String cargoClass) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullExcess> findByHullRef2(String hullRef) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullExcess> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<HullExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<HullExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<HullExcess> findByCargoClass2(String cargoClass) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullExcess> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullExcess> findByQuantity(int quantity) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullExcess> findByQuantity2(int quantity) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullExcess> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullExcess> findByCargoClass3(String cargoClass) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullExcess> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullExcess> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullExcess> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullExcess> findByHullRef3(String hullRef) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullExcess> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullExcess> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullExcess> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullExcess> findByCargoClass4(String cargoClass) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullExcess> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullExcess> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullExcess> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullExcess> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullExcess> findByHullRef4(String hullRef) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullExcess> findByPriority(int priority) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullExcess> findByCargoClass5(String cargoClass) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullExcess> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullExcess> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullExcess> findByHullRef5(String hullRef) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullExcess> findByPriority2(int priority) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullExcess> findByPriority3(int priority) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullExcess> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullExcess> findByPriority4(int priority) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullExcess> findByPriority5(int priority) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<HullExcess> findByPriority6(int priority) {
        String sql = "SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM QNM.HULL_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
