/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSettlementRepository - generated from the policy administration domain model; maintained by hand since 1999-06-09.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads transit settlement for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2020-01-01
 */
@Repository
public class TransitSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitSettlement> MAPPER = (rs, row) -> {
        TransitSettlement entity = new TransitSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public TransitSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitSettlement> findByPriority(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<TransitSettlement> findByTransitRef(String transitRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSettlement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSettlement> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSettlement> findByTransitRef2(String transitRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSettlement> findByCountryCode(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitSettlement> findByRemarks(String remarks) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSettlement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSettlement> findByVesselName(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitSettlement> findByVesselName2(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitSettlement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSettlement> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitSettlement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSettlement> findByTransitRef3(String transitRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSettlement> findByPriority2(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByTransitRef4(String transitRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSettlement> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSettlement> findByVesselName3(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitSettlement> findByPriority3(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByTransitRef5(String transitRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSettlement> findByPriority4(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByVesselName4(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitSettlement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitSettlement> findByPriority5(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSettlement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSettlement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitSettlement> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSettlement> findByCountryCode2(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitSettlement> findByPriority6(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByPriority7(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSettlement> findByRemarks2(String remarks) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSettlement> findByPriority8(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitSettlement> findByPriority9(int priority) {
        String sql = "SELECT SETTLEMENT_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, REMARKS, BROKER_REF FROM QNM.TRANSIT_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
