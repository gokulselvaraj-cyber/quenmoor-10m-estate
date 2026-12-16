/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSalvageRepository - generated from the policy administration domain model; maintained by hand since 2022-03-01.
 */
package com.quenmoor.claims.transit;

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
 * Component that enriches transit salvage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2006-08-07
 */
@Repository
public class TransitSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitSalvage> MAPPER = (rs, row) -> {
        TransitSalvage entity = new TransitSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public TransitSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<TransitSalvage> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByTransitRef(String transitRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSalvage> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSalvage> findByContainerCount(int containerCount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitSalvage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<TransitSalvage> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitSalvage> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<TransitSalvage> findByTransitRef2(String transitRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSalvage> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSalvage> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByContainerCount2(int containerCount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitSalvage> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSalvage> findByTransitRef3(String transitRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSalvage> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSalvage> findByTransitRef4(String transitRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSalvage> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSalvage> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSalvage> findByTransitRef5(String transitRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSalvage> findByTransitRef6(String transitRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSalvage> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSalvage> findBySalvageNo4(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<TransitSalvage> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSalvage> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitSalvage> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSalvage> findBySalvageNo5(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<TransitSalvage> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSalvage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSalvage> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSalvage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSalvage> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT SALVAGE_NO, TRANSIT_REF, CREATED_TS, RATE_PCT, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_SALVAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
