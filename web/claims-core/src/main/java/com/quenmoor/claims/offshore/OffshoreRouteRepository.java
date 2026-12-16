/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRouteRepository - generated from the policy administration domain model; maintained by hand since 2002-05-12.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts offshore route for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1995-11-10
 */
@Repository
public class OffshoreRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreRoute> MAPPER = (rs, row) -> {
        OffshoreRoute entity = new OffshoreRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public OffshoreRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreRoute> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreRoute> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreRoute> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreRoute> findByQuantity(int quantity) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreRoute> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreRoute> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreRoute> findByLineCount(int lineCount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreRoute> findByStatusCode(String statusCode) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreRoute> findByStatusCode2(String statusCode) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreRoute> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreRoute> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<OffshoreRoute> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreRoute> findByLineCount2(int lineCount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreRoute> findByLineCount3(int lineCount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreRoute> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreRoute> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreRoute> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreRoute> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreRoute> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreRoute> findByQuantity2(int quantity) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreRoute> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<OffshoreRoute> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreRoute> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreRoute> findByLineCount4(int lineCount) {
        String sql = "SELECT ROUTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, NET_AMOUNT FROM QNM.OFFSHORE_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
