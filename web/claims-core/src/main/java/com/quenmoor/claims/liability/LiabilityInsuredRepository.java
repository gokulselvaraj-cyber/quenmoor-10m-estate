/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityInsuredRepository - generated from the policy administration domain model; maintained by hand since 2014-10-15.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives liability insured before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2025-06-24
 */
@Repository
public class LiabilityInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityInsured> MAPPER = (rs, row) -> {
        LiabilityInsured entity = new LiabilityInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public LiabilityInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityInsured> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInsured> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInsured> findByStatusCode(String statusCode) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityInsured> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityInsured> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityInsured> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityInsured> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInsured> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityInsured> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInsured> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityInsured> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInsured> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityInsured> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInsured> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityInsured> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityInsured> findByLineCount(int lineCount) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityInsured> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityInsured> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityInsured> findByLineCount2(int lineCount) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<LiabilityInsured> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityInsured> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInsured> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityInsured> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityInsured> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInsured> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityInsured> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityInsured> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInsured> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM QNM.LIABILITY_INSURED WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

}
