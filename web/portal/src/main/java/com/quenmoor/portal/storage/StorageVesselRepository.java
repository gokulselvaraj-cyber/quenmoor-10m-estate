/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageVesselRepository - generated from the policy administration domain model; maintained by hand since 2001-09-20.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens storage vessel once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2023-01-08
 */
@Repository
public class StorageVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageVessel> MAPPER = (rs, row) -> {
        StorageVessel entity = new StorageVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public StorageVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageVessel> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageVessel> findByCargoClass(String cargoClass) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageVessel> findByCountryCode(String countryCode) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageVessel> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageVessel> findByCargoClass2(String cargoClass) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageVessel> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageVessel> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageVessel> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageVessel> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageVessel> findByPriority(int priority) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageVessel> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageVessel> findByStorageRef(String storageRef) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageVessel> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageVessel> findByPriority2(int priority) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageVessel> findByContainerCount(int containerCount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageVessel> findByContainerCount2(int containerCount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageVessel> findByStorageRef2(String storageRef) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageVessel> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageVessel> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageVessel> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageVessel> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageVessel> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageVessel> findByVoyageRef(String voyageRef) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageVessel> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageVessel> findByCargoClass3(String cargoClass) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageVessel> findByContainerCount3(int containerCount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageVessel> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageVessel> findByCargoClass4(String cargoClass) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageVessel> findByCargoClass5(String cargoClass) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageVessel> findByCargoClass6(String cargoClass) {
        String sql = "SELECT VESSEL_NO, STORAGE_REF, LINE_COUNT, CARGO_CLASS, GROSS_AMOUNT FROM QNM.STORAGE_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
