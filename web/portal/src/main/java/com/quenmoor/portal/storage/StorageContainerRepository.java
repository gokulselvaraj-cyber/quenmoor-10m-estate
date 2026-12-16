/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageContainerRepository - generated from the policy administration domain model; maintained by hand since 2009-02-09.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on storage container for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1995-03-19
 */
@Repository
public class StorageContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageContainer> MAPPER = (rs, row) -> {
        StorageContainer entity = new StorageContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public StorageContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageContainer> findByVesselName(String vesselName) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageContainer> findByCreatedBy(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageContainer> findByStorageRef(String storageRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageContainer> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageContainer> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageContainer> findByPerilCode(String perilCode) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageContainer> findByStorageRef2(String storageRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageContainer> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageContainer> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageContainer> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageContainer> findByVesselName2(String vesselName) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageContainer> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageContainer> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageContainer> findByPerilCode2(String perilCode) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageContainer> findByVesselName3(String vesselName) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageContainer> findByRemarks(String remarks) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageContainer> findByStorageRef3(String storageRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageContainer> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageContainer> findByVesselName4(String vesselName) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageContainer> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageContainer> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageContainer> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageContainer> findByRemarks2(String remarks) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<StorageContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<StorageContainer> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageContainer> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageContainer> findByStorageRef4(String storageRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageContainer> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageContainer> findByRemarks3(String remarks) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageContainer> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageContainer> findByPerilCode3(String perilCode) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageContainer> findByVesselName5(String vesselName) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageContainer> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageContainer> findByContainerNo3(String containerNo) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<StorageContainer> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageContainer> findByContainerNo4(String containerNo) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<StorageContainer> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageContainer> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageContainer> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageContainer> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageContainer> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageContainer> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageContainer> findByContainerNo5(String containerNo) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<StorageContainer> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageContainer> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageContainer> findByVesselName6(String vesselName) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageContainer> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageContainer> findByRemarks4(String remarks) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageContainer> findByCreatedBy7(String createdBy) {
        String sql = "SELECT CONTAINER_NO, STORAGE_REF, EXPIRY_DATE, CREATED_BY, APPROVED_FLAG FROM QNM.STORAGE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
