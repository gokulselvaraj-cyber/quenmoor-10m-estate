/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceLineslipRepository - generated from the policy administration domain model; maintained by hand since 2025-02-12.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on reinsurance lineslip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1994-06-25
 */
@Repository
public class ReinsuranceLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceLineslip> MAPPER = (rs, row) -> {
        ReinsuranceLineslip entity = new ReinsuranceLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public ReinsuranceLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceLineslip> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLineslip> findByLineCount(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceLineslip> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceLineslip> findByLineCount2(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByLineCount3(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceLineslip> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLineslip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceLineslip> findByLineCount4(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceLineslip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLineslip> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLineslip> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceLineslip> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLineslip> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLineslip> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLineslip> findByLineCount5(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByLineCount6(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLineslip> findByCountryCode(String countryCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceLineslip> findByCountryCode2(String countryCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceLineslip> findByCountryCode3(String countryCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceLineslip> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLineslip> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceLineslip> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLineslip> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLineslip> findByLineCount7(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLineslip> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLineslip> findByLineCount8(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceLineslip> findByPriority(int priority) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceLineslip> findByLineCount9(int lineCount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceLineslip> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLineslip> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLineslip> findByPriority2(int priority) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceLineslip> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLineslip> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceLineslip> findByCountryCode4(String countryCode) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceLineslip> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceLineslip> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLineslip> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM QNM.REINSURANCE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
