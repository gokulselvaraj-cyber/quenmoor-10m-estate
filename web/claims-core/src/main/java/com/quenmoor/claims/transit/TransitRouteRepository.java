/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRouteRepository - generated from the policy administration domain model; maintained by hand since 2020-04-11.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts transit route for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2025-12-25
 */
@Repository
public class TransitRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitRoute> MAPPER = (rs, row) -> {
        TransitRoute entity = new TransitRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public TransitRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitRoute> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByTransitRef(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByLineCount(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitRoute> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitRoute> findByPriority(int priority) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRoute> findByLineCount2(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitRoute> findByLineCount3(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRoute> findByTransitRef2(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByPriority2(int priority) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitRoute> findByTransitRef3(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitRoute> findByPriority3(int priority) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitRoute> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitRoute> findByPriority4(int priority) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitRoute> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitRoute> findByPriority5(int priority) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitRoute> findByTransitRef4(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByTransitRef5(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByRouteNo6(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRoute> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitRoute> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitRoute> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitRoute> findByRouteNo7(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitRoute> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByLineCount4(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitRoute> findByRouteNo8(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRoute> findByTransitRef6(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByLineCount5(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitRoute> findByRouteNo9(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitRoute> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRoute> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByTransitRef7(String transitRef) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRoute> findByPriority6(int priority) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitRoute> findByRouteNo10(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitRoute> findByRouteNo11(String routeNo) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<TransitRoute> findByLineCount6(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByLineCount7(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRoute> findByLineCount8(int lineCount) {
        String sql = "SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM QNM.TRANSIT_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
