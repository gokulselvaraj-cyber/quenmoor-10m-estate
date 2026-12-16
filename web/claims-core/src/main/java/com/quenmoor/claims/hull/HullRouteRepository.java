/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRouteRepository - generated from the policy administration domain model; maintained by hand since 2001-02-24.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles hull route for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2020-02-09
 */
@Repository
public class HullRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullRoute> MAPPER = (rs, row) -> {
        HullRoute entity = new HullRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public HullRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullRoute> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<HullRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<HullRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<HullRoute> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullRoute> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullRoute> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullRoute> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullRoute> findByHullRef(String hullRef) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRoute> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullRoute> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullRoute> findByPriority(int priority) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<HullRoute> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullRoute> findByHullRef2(String hullRef) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRoute> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<HullRoute> findByRouteNo6(String routeNo) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<HullRoute> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullRoute> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, HULL_REF, CURRENCY_CODE, GROSS_AMOUNT, PRIORITY FROM QNM.HULL_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
