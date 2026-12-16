/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySettlementRepository - generated from the policy administration domain model; maintained by hand since 1994-07-05.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags liability settlement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2009-08-25
 */
@Repository
public class LiabilitySettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilitySettlement> MAPPER = (rs, row) -> {
        LiabilitySettlement entity = new LiabilitySettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public LiabilitySettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilitySettlement> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<LiabilitySettlement> findByPriority(int priority) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilitySettlement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilitySettlement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySettlement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySettlement> findByPriority2(int priority) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilitySettlement> findBySettlementNo2(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<LiabilitySettlement> findByPriority3(int priority) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilitySettlement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySettlement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilitySettlement> findByPriority4(int priority) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilitySettlement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilitySettlement> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySettlement> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilitySettlement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySettlement> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySettlement> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilitySettlement> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySettlement> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySettlement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilitySettlement> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilitySettlement> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySettlement> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM QNM.LIABILITY_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
