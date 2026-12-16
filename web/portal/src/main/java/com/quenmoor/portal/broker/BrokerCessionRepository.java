/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCessionRepository - generated from the policy administration domain model; maintained by hand since 1994-04-20.
 */
package com.quenmoor.portal.broker;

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
 * Component that posts broker cession when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2005-08-07
 */
@Repository
public class BrokerCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerCession> MAPPER = (rs, row) -> {
        BrokerCession entity = new BrokerCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public BrokerCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerCession> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCession> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCession> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCession> findByVesselName(String vesselName) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCession> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCession> findByPerilCode(String perilCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerCession> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCession> findByRemarks(String remarks) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerCession> findByVesselName2(String vesselName) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCession> findByCargoClass(String cargoClass) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCession> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCession> findByPerilCode2(String perilCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<BrokerCession> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByContainerCount(int containerCount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCession> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCession> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCession> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCession> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByContainerCount2(int containerCount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCession> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByPerilCode3(String perilCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerCession> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCession> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<BrokerCession> findByVesselName3(String vesselName) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCession> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCession> findByRemarks2(String remarks) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerCession> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCession> findByQuantity(int quantity) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCession> findByQuantity2(int quantity) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCession> findByContainerCount3(int containerCount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCession> findByVesselName4(String vesselName) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCession> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCession> findByStatusCode(String statusCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCession> findByQuantity3(int quantity) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<BrokerCession> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCession> findByContainerCount4(int containerCount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCession> findByQuantity4(int quantity) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCession> findByQuantity5(int quantity) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCession> findByStatusCode2(String statusCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCession> findByPerilCode4(String perilCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerCession> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCession> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<BrokerCession> findByPerilCode5(String perilCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerCession> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCession> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCession> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCession> findByPerilCode6(String perilCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerCession> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByStatusCode3(String statusCode) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCession> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCession> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCession> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, BROKER_REF, DEDUCTIBLE_AMOUNT, REMARKS, CONTAINER_COUNT FROM QNM.BROKER_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
