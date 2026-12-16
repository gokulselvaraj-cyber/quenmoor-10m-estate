/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPaymentRepository - generated from the policy administration domain model; maintained by hand since 1998-03-27.
 */
package com.quenmoor.portal.inland;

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
 * Component that reconciles inland payment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2011-02-08
 */
@Repository
public class InlandPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandPayment> MAPPER = (rs, row) -> {
        InlandPayment entity = new InlandPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public InlandPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandPayment> findByStatusCode(String statusCode) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandPayment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandPayment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPayment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPayment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandPayment> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPayment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandPayment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandPayment> findByInlandRef(String inlandRef) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPayment> findByInlandRef2(String inlandRef) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPayment> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandPayment> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPayment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandPayment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<InlandPayment> findByPriority(int priority) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandPayment> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPayment> findByPriority2(int priority) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandPayment> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, INLAND_REF, CREATED_TS, PORT_OF_LOADING, GROSS_WEIGHT_KG FROM QNM.INLAND_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
