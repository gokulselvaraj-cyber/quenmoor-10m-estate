/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPaymentRepository - generated from the policy administration domain model; maintained by hand since 2012-05-25.
 */
package com.quenmoor.portal.transit;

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
 * Component that approves transit payment for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2013-01-25
 */
@Repository
public class TransitPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitPayment> MAPPER = (rs, row) -> {
        TransitPayment entity = new TransitPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public TransitPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitPayment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPayment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPayment> findByCreatedBy(String createdBy) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPayment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<TransitPayment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitPayment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPayment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitPayment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitPayment> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPayment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitPayment> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPayment> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPayment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitPayment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitPayment> findByInsuredName(String insuredName) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPayment> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitPayment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPayment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitPayment> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPayment> findByInsuredName2(String insuredName) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPayment> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPayment> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPayment> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPayment> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPayment> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM QNM.TRANSIT_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
