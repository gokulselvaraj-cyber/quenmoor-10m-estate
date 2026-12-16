/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerExposureRepository - generated from the policy administration domain model; maintained by hand since 2007-04-26.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles broker exposure once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2003-04-21
 */
@Repository
public class BrokerExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerExposure> MAPPER = (rs, row) -> {
        BrokerExposure entity = new BrokerExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public BrokerExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerExposure> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerExposure> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerExposure> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerExposure> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerExposure> findByRemarks(String remarks) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerExposure> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<BrokerExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerExposure> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerExposure> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerExposure> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerExposure> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerExposure> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerExposure> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerExposure> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerExposure> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerExposure> findByRemarks2(String remarks) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerExposure> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerExposure> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerExposure> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

}
