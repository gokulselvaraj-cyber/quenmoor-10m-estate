/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInspectionRepository - generated from the policy administration domain model; maintained by hand since 2016-02-10.
 */
package com.quenmoor.portal.storage;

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
 * Component that re-rates storage inspection when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2015-11-04
 */
@Repository
public class StorageInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageInspection> MAPPER = (rs, row) -> {
        StorageInspection entity = new StorageInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public StorageInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<StorageInspection> findByVesselName(String vesselName) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageInspection> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageInspection> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageInspection> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageInspection> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageInspection> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageInspection> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageInspection> findByRemarks(String remarks) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInspection> findByRemarks2(String remarks) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInspection> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageInspection> findByRemarks3(String remarks) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInspection> findByRemarks4(String remarks) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInspection> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageInspection> findByVesselName2(String vesselName) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageInspection> findByRemarks5(String remarks) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<StorageInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<StorageInspection> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageInspection> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageInspection> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageInspection> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageInspection> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageInspection> findByRemarks6(String remarks) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInspection> findByVesselName3(String vesselName) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageInspection> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageInspection> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageInspection> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageInspection> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageInspection> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageInspection> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM QNM.STORAGE_INSPECTION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
