/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAdjusterRepository - generated from the policy administration domain model; maintained by hand since 2016-06-25.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads reinsurance adjuster so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2006-09-23
 */
@Repository
public class ReinsuranceAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceAdjuster> MAPPER = (rs, row) -> {
        ReinsuranceAdjuster entity = new ReinsuranceAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public ReinsuranceAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceAdjuster> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAdjuster> findByCreatedBy(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceAdjuster> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAdjuster> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceAdjuster> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceAdjuster> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<ReinsuranceAdjuster> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAdjuster> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAdjuster> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceAdjuster> findByCreatedBy3(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceAdjuster> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAdjuster> findByLineCount(int lineCount) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceAdjuster> findByCreatedBy4(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceAdjuster> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceAdjuster> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAdjuster> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByAdjusterNo2(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<ReinsuranceAdjuster> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAdjuster> findByLineCount2(int lineCount) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceAdjuster> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAdjuster> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAdjuster> findByCreatedBy5(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceAdjuster> findByCreatedBy6(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceAdjuster> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAdjuster> findByLineCount3(int lineCount) {
        String sql = "SELECT ADJUSTER_NO, REINSURANCE_REF, CREATED_BY, BROKER_REF, LINE_COUNT FROM QNM.REINSURANCE_ADJUSTER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
