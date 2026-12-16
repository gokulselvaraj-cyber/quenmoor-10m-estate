/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2012-03-03.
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
 * Component that recalculates broker accumulation for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2019-11-21
 */
@Repository
public class BrokerAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerAccumulation> MAPPER = (rs, row) -> {
        BrokerAccumulation entity = new BrokerAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public BrokerAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerAccumulation> findByLineCount(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findByStatusCode(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByCargoClass(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerAccumulation> findByLineCount2(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findByLineCount3(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerAccumulation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerAccumulation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAccumulation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerAccumulation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerAccumulation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByLineCount4(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerAccumulation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<BrokerAccumulation> findByLineCount5(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<BrokerAccumulation> findByLineCount6(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findByStatusCode2(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerAccumulation> findByLineCount7(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findByStatusCode3(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByLineCount8(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerAccumulation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerAccumulation> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerAccumulation> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerAccumulation> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerAccumulation> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerAccumulation> findByStatusCode4(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<BrokerAccumulation> findByContainerCount(int containerCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerAccumulation> findByCargoClass5(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerAccumulation> findByStatusCode5(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByCargoClass6(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByContainerCount2(int containerCount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerAccumulation> findByStatusCode6(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerAccumulation> findByCargoClass7(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerAccumulation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<BrokerAccumulation> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerAccumulation> findByStatusCode7(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerAccumulation> findByCargoClass8(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerAccumulation> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, BROKER_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.BROKER_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
