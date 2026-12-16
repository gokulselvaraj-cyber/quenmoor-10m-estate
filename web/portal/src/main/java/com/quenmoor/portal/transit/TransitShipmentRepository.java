/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitShipmentRepository - generated from the policy administration domain model; maintained by hand since 2013-11-20.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates transit shipment when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2019-05-03
 */
@Repository
public class TransitShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitShipment> MAPPER = (rs, row) -> {
        TransitShipment entity = new TransitShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public TransitShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitShipment> findByTransitRef(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitShipment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitShipment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitShipment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitShipment> findByTransitRef2(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByTransitRef3(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByTransitRef4(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByPriority(int priority) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitShipment> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitShipment> findByStatusCode(String statusCode) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitShipment> findByCargoClass(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitShipment> findByPriority2(int priority) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitShipment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitShipment> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitShipment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitShipment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitShipment> findByVesselName(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitShipment> findByVesselName2(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitShipment> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitShipment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitShipment> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitShipment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitShipment> findByVesselName3(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitShipment> findByPriority3(int priority) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitShipment> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitShipment> findByStatusCode2(String statusCode) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitShipment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitShipment> findByTransitRef5(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitShipment> findByStatusCode3(String statusCode) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitShipment> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitShipment> findByTransitRef6(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByTransitRef7(String transitRef) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<TransitShipment> findByPriority4(int priority) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitShipment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitShipment> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitShipment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitShipment> findByVesselName4(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitShipment> findByStatusCode4(String statusCode) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitShipment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitShipment> findByPriority5(int priority) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitShipment> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitShipment> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitShipment> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM QNM.TRANSIT_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
