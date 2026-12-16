/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityExclusionRepository - generated from the policy administration domain model; maintained by hand since 2013-08-27.
 */
package com.quenmoor.portal.liability;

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
 * Component that reports on liability exclusion for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2024-06-16
 */
@Repository
public class LiabilityExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityExclusion> MAPPER = (rs, row) -> {
        LiabilityExclusion entity = new LiabilityExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public LiabilityExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityExclusion> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExclusion> findByCargoClass(String cargoClass) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityExclusion> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityExclusion> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityExclusion> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findByCargoClass2(String cargoClass) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityExclusion> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExclusion> findByCargoClass3(String cargoClass) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityExclusion> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityExclusion> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityExclusion> findByCargoClass4(String cargoClass) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityExclusion> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExclusion> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityExclusion> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityExclusion> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExclusion> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<LiabilityExclusion> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityExclusion> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityExclusion> findByCargoClass5(String cargoClass) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityExclusion> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityExclusion> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExclusion> findByLineCount(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityExclusion> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityExclusion> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExclusion> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityExclusion> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<LiabilityExclusion> findByLineCount2(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityExclusion> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExclusion> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityExclusion> findByCargoClass6(String cargoClass) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityExclusion> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityExclusion> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExclusion> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM QNM.LIABILITY_EXCLUSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
