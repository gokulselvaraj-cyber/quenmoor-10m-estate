/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2007-01-16.
 */
package com.quenmoor.portal.offshore;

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
 * Component that loads offshore recovery for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2000-08-25
 */
@Repository
public class OffshoreRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreRecovery> MAPPER = (rs, row) -> {
        OffshoreRecovery entity = new OffshoreRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public OffshoreRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreRecovery> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreRecovery> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreRecovery> findByCargoClass(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreRecovery> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreRecovery> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreRecovery> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreRecovery> findByQuantity(int quantity) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreRecovery> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreRecovery> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreRecovery> findByPerilCode(String perilCode) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreRecovery> findByPerilCode2(String perilCode) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreRecovery> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreRecovery> findByPerilCode3(String perilCode) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreRecovery> findByPerilCode4(String perilCode) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreRecovery> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreRecovery> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreRecovery> findByQuantity2(int quantity) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreRecovery> findByQuantity3(int quantity) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreRecovery> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreRecovery> findByContainerCount(int containerCount) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<OffshoreRecovery> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<OffshoreRecovery> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreRecovery> findByPerilCode5(String perilCode) {
        String sql = "SELECT RECOVERY_NO, OFFSHORE_REF, SETTLEMENT_DATE, CONTAINER_COUNT, APPROVED_FLAG FROM QNM.OFFSHORE_RECOVERY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
