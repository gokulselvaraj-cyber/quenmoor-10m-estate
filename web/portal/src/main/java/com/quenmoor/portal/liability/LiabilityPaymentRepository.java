/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPaymentRepository - generated from the policy administration domain model; maintained by hand since 2007-03-05.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates liability payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1998-04-02
 */
@Repository
public class LiabilityPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityPayment> MAPPER = (rs, row) -> {
        LiabilityPayment entity = new LiabilityPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public LiabilityPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityPayment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityPayment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityPayment> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<LiabilityPayment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityPayment> findByPerilCode(String perilCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityPayment> findByPerilCode2(String perilCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityPayment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityPayment> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityPayment> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityPayment> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityPayment> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPayment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityPayment> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityPayment> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityPayment> findByPerilCode3(String perilCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityPayment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityPayment> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityPayment> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityPayment> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, LIABILITY_REF, TREATY_REF, CONTAINER_COUNT, VOYAGE_REF FROM QNM.LIABILITY_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
