/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPaymentRepository - generated from the policy administration domain model; maintained by hand since 2020-10-24.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses hull payment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2006-11-11
 */
@Repository
public class HullPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullPayment> MAPPER = (rs, row) -> {
        HullPayment entity = new HullPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public HullPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullPayment> findByVesselName(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullPayment> findByVesselName2(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByVesselName3(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<HullPayment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullPayment> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullPayment> findByLineCount(int lineCount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPayment> findByLineCount2(int lineCount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPayment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<HullPayment> findByVesselName4(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByVesselName5(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByPaymentNo3(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<HullPayment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPayment> findByLineCount3(int lineCount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPayment> findByPaymentNo4(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<HullPayment> findByPaymentNo5(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<HullPayment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullPayment> findByPaymentNo6(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<HullPayment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPayment> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullPayment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPayment> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullPayment> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullPayment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPayment> findByVesselName6(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByVesselName7(String vesselName) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPayment> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullPayment> findByLineCount4(int lineCount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPayment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPayment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPayment> findByHullRef(String hullRef) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPayment> findByLineCount5(int lineCount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPayment> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullPayment> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPayment> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullPayment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPayment> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, HULL_REF, PORT_OF_DISCHARGE, LINE_COUNT, LIEN_FLAG FROM QNM.HULL_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
