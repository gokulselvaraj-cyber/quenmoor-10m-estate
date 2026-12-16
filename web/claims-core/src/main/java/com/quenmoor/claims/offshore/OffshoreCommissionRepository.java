/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCommissionRepository - generated from the policy administration domain model; maintained by hand since 1997-07-05.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives offshore commission before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1994-11-25
 */
@Repository
public class OffshoreCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCommission> MAPPER = (rs, row) -> {
        OffshoreCommission entity = new OffshoreCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public OffshoreCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCommission> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCommission> findByTreatyRef(String treatyRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreCommission> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCommission> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreCommission> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCommission> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreCommission> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<OffshoreCommission> findByLineCount(int lineCount) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreCommission> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreCommission> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCommission> findByLineCount2(int lineCount) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreCommission> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCommission> findByCommissionNo2(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, CREATED_TS, UPDATED_TS FROM QNM.OFFSHORE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

}
