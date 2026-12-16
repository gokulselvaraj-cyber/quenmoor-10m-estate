/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerInspectionRepository - generated from the policy administration domain model; maintained by hand since 1996-02-04.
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
 * Component that re-rates broker inspection for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1998-10-18
 */
@Repository
public class BrokerInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerInspection> MAPPER = (rs, row) -> {
        BrokerInspection entity = new BrokerInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public BrokerInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerInspection> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<BrokerInspection> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByQuantity(int quantity) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerInspection> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerInspection> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findByInsuredName(String insuredName) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerInspection> findByContainerCount(int containerCount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerInspection> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerInspection> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<BrokerInspection> findByQuantity2(int quantity) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerInspection> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInspection> findByCountryCode(String countryCode) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerInspection> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInspection> findByInsuredName2(String insuredName) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerInspection> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerInspection> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerInspection> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerInspection> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<BrokerInspection> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerInspection> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerInspection> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findByInsuredName3(String insuredName) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerInspection> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerInspection> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByQuantity3(int quantity) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerInspection> findByInspectionNo4(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<BrokerInspection> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerInspection> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerInspection> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerInspection> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerInspection> findByCountryCode2(String countryCode) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerInspection> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerInspection> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerInspection> findByInspectionNo5(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<BrokerInspection> findByInsuredName4(String insuredName) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerInspection> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInspection> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInspection> findByCountryCode3(String countryCode) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerInspection> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerInspection> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerInspection> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, BROKER_REF, INSURED_NAME, QUANTITY, CANCELLED_FLAG FROM QNM.BROKER_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
