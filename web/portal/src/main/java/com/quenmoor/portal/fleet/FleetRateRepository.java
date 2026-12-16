/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRateRepository - generated from the policy administration domain model; maintained by hand since 1995-06-10.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives fleet rate before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2021-01-07
 */
@Repository
public class FleetRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetRate> MAPPER = (rs, row) -> {
        FleetRate entity = new FleetRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public FleetRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetRate> findByInsuredName(String insuredName) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRate> findByLineCount(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByFleetRef(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByLineCount2(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByStatusCode(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetRate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByFleetRef2(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<FleetRate> findByStatusCode2(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetRate> findByStatusCode3(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetRate> findByLineCount3(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetRate> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByInsuredName2(String insuredName) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRate> findByLineCount4(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByLineCount5(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByStatusCode4(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetRate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetRate> findByStatusCode5(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<FleetRate> findByInsuredName3(String insuredName) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRate> findByLineCount6(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByStatusCode6(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetRate> findByInsuredName4(String insuredName) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRate> findByFleetRef3(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByInsuredName5(String insuredName) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRate> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByInsuredName6(String insuredName) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<FleetRate> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<FleetRate> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetRate> findByFleetRef4(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetRate> findByFleetRef5(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByFleetRef6(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByRateNo5(String rateNo) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<FleetRate> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRate> findByLineCount7(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByLineCount8(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByFleetRef7(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetRate> findByLineCount9(int lineCount) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRate> findByFleetRef8(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByFleetRef9(String fleetRef) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRate> findByStatusCode7(String statusCode) {
        String sql = "SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
