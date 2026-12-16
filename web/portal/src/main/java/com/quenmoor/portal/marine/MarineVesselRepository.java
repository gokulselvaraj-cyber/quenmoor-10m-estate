/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineVesselRepository - generated from the policy administration domain model; maintained by hand since 2016-07-06.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates marine vessel ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2017-08-02
 */
@Repository
public class MarineVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineVessel> MAPPER = (rs, row) -> {
        MarineVessel entity = new MarineVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public MarineVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineVessel> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineVessel> findByMarineRef(String marineRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVessel> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineVessel> findByVesselName(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByVesselName2(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByCreatedBy(String createdBy) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineVessel> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<MarineVessel> findByCreatedBy2(String createdBy) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineVessel> findByContainerCount(int containerCount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineVessel> findByRemarks(String remarks) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineVessel> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<MarineVessel> findByVesselNo3(String vesselNo) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<MarineVessel> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineVessel> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByContainerCount2(int containerCount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineVessel> findByCreatedBy3(String createdBy) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineVessel> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineVessel> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineVessel> findByRemarks2(String remarks) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineVessel> findByCreatedBy4(String createdBy) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineVessel> findByRemarks3(String remarks) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineVessel> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineVessel> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineVessel> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineVessel> findByVesselName3(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineVessel> findByVoyageRef(String voyageRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineVessel> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineVessel> findByCreatedBy5(String createdBy) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineVessel> findByVesselName4(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineVessel> findByVesselName5(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByVesselNo4(String vesselNo) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<MarineVessel> findByVesselName6(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByMarineRef2(String marineRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVessel> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByMarineRef3(String marineRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVessel> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineVessel> findByCreatedBy6(String createdBy) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineVessel> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineVessel> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineVessel> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineVessel> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineVessel> findByVesselName7(String vesselName) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineVessel> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineVessel> findByMarineRef4(String marineRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVessel> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineVessel> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineVessel> findByMarineRef5(String marineRef) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVessel> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineVessel> findByVesselNo5(String vesselNo) {
        String sql = "SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM QNM.MARINE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

}
