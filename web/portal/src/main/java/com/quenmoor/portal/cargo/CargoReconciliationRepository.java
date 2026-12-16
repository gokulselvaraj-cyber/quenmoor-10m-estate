/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2002-08-27.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags cargo reconciliation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2022-03-26
 */
@Repository
public class CargoReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoReconciliation> MAPPER = (rs, row) -> {
        CargoReconciliation entity = new CargoReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public CargoReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoReconciliation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoReconciliation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoReconciliation> findByCargoClass(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByStatusCode(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoReconciliation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<CargoReconciliation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReconciliation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoReconciliation> findByQuantity(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoReconciliation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<CargoReconciliation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoReconciliation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<CargoReconciliation> findByCargoClass5(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReconciliation> findByCargoClass6(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoReconciliation> findByCargoClass7(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoReconciliation> findByCargoRef(String cargoRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoReconciliation> findByQuantity2(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoReconciliation> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReconciliation> findByQuantity3(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoReconciliation> findByQuantity4(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoReconciliation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoReconciliation> findByStatusCode2(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoReconciliation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoReconciliation> findByCargoRef2(String cargoRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoReconciliation> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoReconciliation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoReconciliation> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoReconciliation> findByStatusCode3(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoReconciliation> findByCargoRef3(String cargoRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoReconciliation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoReconciliation> findByCargoRef4(String cargoRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoReconciliation> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReconciliation> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoReconciliation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoReconciliation> findByQuantity5(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoReconciliation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoReconciliation> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoReconciliation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoReconciliation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoReconciliation> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoReconciliation> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoReconciliation> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoReconciliation> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoReconciliation> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoReconciliation> findByStatusCode4(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoReconciliation> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoReconciliation> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoReconciliation> findByCargoClass8(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, CARGO_REF, TAX_AMOUNT, NET_AMOUNT, GROSS_WEIGHT_KG FROM QNM.CARGO_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
