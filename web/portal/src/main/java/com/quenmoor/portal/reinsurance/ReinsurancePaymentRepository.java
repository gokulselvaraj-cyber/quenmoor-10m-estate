/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePaymentRepository - generated from the policy administration domain model; maintained by hand since 1998-05-24.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance payment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2015-01-20
 */
@Repository
public class ReinsurancePaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsurancePayment> MAPPER = (rs, row) -> {
        ReinsurancePayment entity = new ReinsurancePayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public ReinsurancePaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsurancePayment> findByQuantity(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByCreatedBy(String createdBy) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePayment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsurancePayment> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePayment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByQuantity2(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ReinsurancePayment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePayment> findByPerilCode(String perilCode) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsurancePayment> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePayment> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePayment> findByQuantity3(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByQuantity4(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ReinsurancePayment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePayment> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByCargoClass(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePayment> findByPaymentNo3(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ReinsurancePayment> findByCreatedBy4(String createdBy) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePayment> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByCreatedBy5(String createdBy) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePayment> findByPerilCode2(String perilCode) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsurancePayment> findByQuantity5(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByQuantity6(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePayment> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePayment> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePayment> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByQuantity7(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePayment> findByQuantity8(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByQuantity9(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByPerilCode3(String perilCode) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsurancePayment> findByQuantity10(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByPaymentNo4(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ReinsurancePayment> findByQuantity11(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsurancePayment> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePayment> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePayment> findByCreatedBy6(String createdBy) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePayment> findByPerilCode4(String perilCode) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsurancePayment> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePayment> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePayment> findByQuantity12(int quantity) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsurancePayment> findByReserveAmount8(BigDecimal reserveAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePayment> findByPaymentNo5(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ReinsurancePayment> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePayment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM QNM.REINSURANCE_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
