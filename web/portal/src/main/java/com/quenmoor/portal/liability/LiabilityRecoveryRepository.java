/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2008-06-12.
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
 * Component that reconciles liability recovery for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2006-01-10
 */
@Repository
public class LiabilityRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityRecovery> MAPPER = (rs, row) -> {
        LiabilityRecovery entity = new LiabilityRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public LiabilityRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityRecovery> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<LiabilityRecovery> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRecovery> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRecovery> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityRecovery> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRecovery> findByPriority(int priority) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityRecovery> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<LiabilityRecovery> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityRecovery> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRecovery> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRecovery> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRecovery> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRecovery> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityRecovery> findByRecoveryNo3(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<LiabilityRecovery> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRecovery> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityRecovery> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityRecovery> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRecovery> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRecovery> findByLiabilityRef8(String liabilityRef) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRecovery> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM QNM.LIABILITY_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
