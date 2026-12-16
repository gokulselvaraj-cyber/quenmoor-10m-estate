/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitLineslipRepository - generated from the policy administration domain model; maintained by hand since 2006-01-24.
 */
package com.quenmoor.claims.transit;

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
 * Component that extracts transit lineslip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2004-10-09
 */
@Repository
public class TransitLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitLineslip> MAPPER = (rs, row) -> {
        TransitLineslip entity = new TransitLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public TransitLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitLineslip> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitLineslip> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitLineslip> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitLineslip> findByPriority(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByCargoClass(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLineslip> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByPriority2(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLineslip> findByTransitRef(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByLineslipNo4(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByCargoClass4(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByTransitRef2(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitLineslip> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLineslip> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitLineslip> findByCargoClass5(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitLineslip> findByTransitRef3(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByCargoClass6(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findByPriority3(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByTransitRef4(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByLineslipNo5(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitLineslip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitLineslip> findByPriority4(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByLineslipNo6(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByTransitRef5(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByPriority5(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitLineslip> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitLineslip> findByTransitRef6(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByPriority6(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByPriority7(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLineslip> findByCargoClass7(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitLineslip> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitLineslip> findByLineslipNo7(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitLineslip> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByLineslipNo8(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByLineslipNo9(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByRatePct9(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByTransitRef7(String transitRef) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLineslip> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLineslip> findByLineslipNo10(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByRatePct10(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitLineslip> findByLineslipNo11(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<TransitLineslip> findByPriority8(int priority) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLineslip> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM QNM.TRANSIT_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
