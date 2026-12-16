/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRouteRepository - generated from the policy administration domain model; maintained by hand since 2019-07-03.
 */
package com.quenmoor.claims.broker;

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
 * Component that reverses broker route when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2014-03-08
 */
@Repository
public class BrokerRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerRoute> MAPPER = (rs, row) -> {
        BrokerRoute entity = new BrokerRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public BrokerRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerRoute> findByCargoClass(String cargoClass) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerRoute> findByPriority(int priority) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerRoute> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerRoute> findByPerilCode(String perilCode) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<BrokerRoute> findByLineCount(int lineCount) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerRoute> findByPerilCode2(String perilCode) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerRoute> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerRoute> findByContactEmail(String contactEmail) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerRoute> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRoute> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerRoute> findByLineCount2(int lineCount) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerRoute> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerRoute> findByRemarks(String remarks) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRoute> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerRoute> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerRoute> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<BrokerRoute> findByPerilCode3(String perilCode) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerRoute> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerRoute> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerRoute> findByLineCount3(int lineCount) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerRoute> findByLineCount4(int lineCount) {
        String sql = "SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.BROKER_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
