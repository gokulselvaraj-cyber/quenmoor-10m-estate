/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerShipmentRepository - generated from the policy administration domain model; maintained by hand since 2008-02-22.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses broker shipment ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2011-05-05
 */
@Repository
public class BrokerShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerShipment> MAPPER = (rs, row) -> {
        BrokerShipment entity = new BrokerShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public BrokerShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerShipment> findByLineCount(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerShipment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerShipment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByPriority(int priority) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerShipment> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerShipment> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<BrokerShipment> findByRemarks(String remarks) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerShipment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerShipment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerShipment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerShipment> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByStatusCode(String statusCode) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerShipment> findByPriority2(int priority) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerShipment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerShipment> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerShipment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerShipment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerShipment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerShipment> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerShipment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerShipment> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerShipment> findByLineCount2(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerShipment> findByPriority3(int priority) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerShipment> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByRemarks2(String remarks) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerShipment> findByShipmentNo2(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<BrokerShipment> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerShipment> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerShipment> findByLineCount3(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerShipment> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByPriority4(int priority) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerShipment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerShipment> findByPerilCode(String perilCode) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerShipment> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerShipment> findByRemarks3(String remarks) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerShipment> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByPriority5(int priority) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerShipment> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerShipment> findByRemarks4(String remarks) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerShipment> findByPriority6(int priority) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerShipment> findByLineCount4(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerShipment> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerShipment> findByBrokerRef9(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByShipmentNo3(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<BrokerShipment> findByLineCount5(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerShipment> findByBrokerRef10(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByPerilCode2(String perilCode) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerShipment> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerShipment> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerShipment> findByRemarks5(String remarks) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerShipment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerShipment> findByStatusCode2(String statusCode) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerShipment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerShipment> findByBrokerRef11(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerShipment> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.BROKER_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
