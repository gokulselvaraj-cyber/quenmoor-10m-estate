/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePaymentRepository - generated from the policy administration domain model; maintained by hand since 1997-11-04.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses offshore payment before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2005-03-10
 */
@Repository
public class OffshorePaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshorePayment> MAPPER = (rs, row) -> {
        OffshorePayment entity = new OffshorePayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public OffshorePaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshorePayment> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshorePayment> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshorePayment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePayment> findByQuantity(int quantity) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshorePayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<OffshorePayment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePayment> findByCargoClass(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshorePayment> findByInsuredName(String insuredName) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshorePayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<OffshorePayment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshorePayment> findByQuantity2(int quantity) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshorePayment> findByInsuredName2(String insuredName) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshorePayment> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePayment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshorePayment> findByLineCount(int lineCount) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshorePayment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshorePayment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshorePayment> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshorePayment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshorePayment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshorePayment> findByPaymentNo3(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<OffshorePayment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshorePayment> findByQuantity3(int quantity) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshorePayment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePayment> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshorePayment> findByInsuredName3(String insuredName) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshorePayment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshorePayment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshorePayment> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshorePayment> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshorePayment> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshorePayment> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshorePayment> findByLineCount2(int lineCount) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshorePayment> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshorePayment> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshorePayment> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM QNM.OFFSHORE_PAYMENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
