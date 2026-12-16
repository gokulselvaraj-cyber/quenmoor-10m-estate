/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectShipmentRepository - generated from the policy administration domain model; maintained by hand since 1999-04-14.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles project shipment for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2019-09-17
 */
@Repository
public class ProjectShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectShipment> MAPPER = (rs, row) -> {
        ProjectShipment entity = new ProjectShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public ProjectShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectShipment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectShipment> findByVesselName(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectShipment> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectShipment> findByVesselName2(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectShipment> findByLineCount(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectShipment> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findByVesselName3(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectShipment> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findByCargoClass(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectShipment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByProjectRef(String projectRef) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectShipment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByVesselName4(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectShipment> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByShipmentNo2(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectShipment> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectShipment> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectShipment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectShipment> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByShipmentNo3(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectShipment> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByShipmentNo4(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectShipment> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectShipment> findByVesselName5(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectShipment> findByLineCount2(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectShipment> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectShipment> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectShipment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectShipment> findByShipmentNo5(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectShipment> findByShipmentNo6(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectShipment> findByLineCount3(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectShipment> findByShipmentNo7(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByLineCount4(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectShipment> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectShipment> findByShipmentNo8(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByShipmentNo9(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectShipment> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByDeductibleAmount10(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectShipment> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectShipment> findByShipmentNo10(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ProjectShipment> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM QNM.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
