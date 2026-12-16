/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAdjusterRepository - generated from the policy administration domain model; maintained by hand since 2016-03-11.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates broker adjuster ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2021-07-28
 */
@Repository
public class BrokerAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerAdjuster> MAPPER = (rs, row) -> {
        BrokerAdjuster entity = new BrokerAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public BrokerAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerAdjuster> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerAdjuster> findByStatusCode(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAdjuster> findByStatusCode2(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAdjuster> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerAdjuster> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAdjuster> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAdjuster> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByQuantity(int quantity) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerAdjuster> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerAdjuster> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByPerilCode(String perilCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerAdjuster> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByPerilCode2(String perilCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerAdjuster> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAdjuster> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<BrokerAdjuster> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAdjuster> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByQuantity2(int quantity) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerAdjuster> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerAdjuster> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAdjuster> findByStatusCode3(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAdjuster> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerAdjuster> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAdjuster> findByAdjusterNo2(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<BrokerAdjuster> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAdjuster> findByPerilCode3(String perilCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerAdjuster> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerAdjuster> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAdjuster> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerAdjuster> findByStatusCode4(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAdjuster> findByQuantity3(int quantity) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerAdjuster> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerAdjuster> findByQuantity4(int quantity) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerAdjuster> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAdjuster> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerAdjuster> findByStatusCode5(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAdjuster> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAdjuster> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAdjuster> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerAdjuster> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByCancelledFlag10(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerAdjuster> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAdjuster> findByAdjusterNo3(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<BrokerAdjuster> findByQuantity5(int quantity) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerAdjuster> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, BROKER_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.BROKER_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
