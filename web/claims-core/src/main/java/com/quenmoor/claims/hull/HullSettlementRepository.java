/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSettlementRepository - generated from the policy administration domain model; maintained by hand since 2019-02-16.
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
 * Component that approves hull settlement for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2010-04-14
 */
@Repository
public class HullSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullSettlement> MAPPER = (rs, row) -> {
        HullSettlement entity = new HullSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public HullSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullSettlement> findByCargoClass(String cargoClass) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSettlement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<HullSettlement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSettlement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSettlement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullSettlement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSettlement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullSettlement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullSettlement> findByQuantity(int quantity) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullSettlement> findByCreatedBy(String createdBy) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSettlement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullSettlement> findByVesselName(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullSettlement> findBySettlementNo2(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<HullSettlement> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSettlement> findBySettlementNo3(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<HullSettlement> findByHullRef(String hullRef) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullSettlement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullSettlement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSettlement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSettlement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullSettlement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullSettlement> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSettlement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullSettlement> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullSettlement> findByCargoClass4(String cargoClass) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSettlement> findByQuantity2(int quantity) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullSettlement> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullSettlement> findBySettlementNo4(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, HULL_REF, VESSEL_NAME, RATE_PCT, EFFECTIVE_DATE FROM QNM.HULL_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

}
