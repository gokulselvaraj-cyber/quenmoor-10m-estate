/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2024-11-05.
 */
package com.quenmoor.portal.marine;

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
 * Component that enriches marine reconciliation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2011-03-25
 */
@Repository
public class MarineReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineReconciliation> MAPPER = (rs, row) -> {
        MarineReconciliation entity = new MarineReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public MarineReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineReconciliation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReconciliation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReconciliation> findByLineCount(int lineCount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineReconciliation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReconciliation> findByVesselName(String vesselName) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReconciliation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineReconciliation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineReconciliation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReconciliation> findByLineCount2(int lineCount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineReconciliation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReconciliation> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineReconciliation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineReconciliation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<MarineReconciliation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineReconciliation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineReconciliation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineReconciliation> findByVesselName2(String vesselName) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReconciliation> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineReconciliation> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReconciliation> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineReconciliation> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineReconciliation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<MarineReconciliation> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<MarineReconciliation> findByReconciliationNo4(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<MarineReconciliation> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReconciliation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReconciliation> findByMarineRef(String marineRef) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReconciliation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineReconciliation> findByMarineRef2(String marineRef) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReconciliation> findByVesselName3(String vesselName) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReconciliation> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReconciliation> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineReconciliation> findByMarineRef3(String marineRef) {
        String sql = "SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM QNM.MARINE_RECONCILIATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

}
