/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPolicyRepository - generated from the policy administration domain model; maintained by hand since 2015-12-10.
 */
package com.quenmoor.claims.liability;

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
 * Component that allocates liability policy for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2004-09-21
 */
@Repository
public class LiabilityPolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityPolicy> MAPPER = (rs, row) -> {
        LiabilityPolicy entity = new LiabilityPolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public LiabilityPolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityPolicy> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPolicy> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPolicy> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityPolicy> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityPolicy> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPolicy> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityPolicy> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByVoyageRef(String voyageRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPolicy> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityPolicy> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityPolicy> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPolicy> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPolicy> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityPolicy> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPolicy> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPolicy> findByLineCount(int lineCount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPolicy> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPolicy> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByLineCount2(int lineCount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPolicy> findByLineCount3(int lineCount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPolicy> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityPolicy> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPolicy> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPolicy> findByLineCount4(int lineCount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPolicy> findByLineCount5(int lineCount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPolicy> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPolicy> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPolicy> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPolicy> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPolicy> findByLineCount6(int lineCount) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPolicy> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPolicy> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityPolicy> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityPolicy> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPolicy> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityPolicy> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPolicy> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPolicy> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPolicy> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPolicy> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPolicy> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM QNM.LIABILITY_POLICY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
