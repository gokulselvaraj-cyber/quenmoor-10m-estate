/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoPaymentRepository - generated from the policy administration domain model; maintained by hand since 2005-11-24.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates cargo payment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1996-08-03
 */
@Repository
public class CargoPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoPayment> MAPPER = (rs, row) -> {
        CargoPayment entity = new CargoPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public CargoPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoPayment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPayment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPayment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPayment> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPayment> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPayment> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<CargoPayment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoPayment> findByRemarks(String remarks) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPayment> findByPriority(int priority) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPayment> findByCargoRef(String cargoRef) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoPayment> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoPayment> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPayment> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoPayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<CargoPayment> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoPayment> findByPriority2(int priority) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPayment> findByPriority3(int priority) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPayment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoPayment> findByPerilCode(String perilCode) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoPayment> findByRemarks2(String remarks) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPayment> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPayment> findByPriority4(int priority) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPayment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoPayment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoPayment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PAYMENT_NO, CARGO_REF, PORT_OF_LOADING, CREATED_TS, RATE_PCT FROM QNM.CARGO_PAYMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
