/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2004-11-15.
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
 * Component that validates storage surveyor for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1994-10-18
 */
@Repository
public class StorageSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageSurveyor> MAPPER = (rs, row) -> {
        StorageSurveyor entity = new StorageSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public StorageSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageSurveyor> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageSurveyor> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageSurveyor> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByStorageRef(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageSurveyor> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageSurveyor> findByStorageRef2(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findByStorageRef3(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findByCountryCode(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageSurveyor> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageSurveyor> findByStorageRef4(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSurveyor> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageSurveyor> findByStorageRef5(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findBySurveyorNo4(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageSurveyor> findByContainerCount(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageSurveyor> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByContainerCount2(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageSurveyor> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSurveyor> findByContainerCount3(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageSurveyor> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSurveyor> findByCountryCode2(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageSurveyor> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByContainerCount4(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageSurveyor> findByCountryCode3(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageSurveyor> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSurveyor> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findBySurveyorNo5(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findByCountryCode4(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageSurveyor> findByContainerCount5(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageSurveyor> findByCountryCode5(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageSurveyor> findByStorageRef6(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findBySurveyorNo6(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageSurveyor> findBySurveyorNo7(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findByContainerCount6(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageSurveyor> findByStorageRef7(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageSurveyor> findBySurveyorNo8(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<StorageSurveyor> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSurveyor> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageSurveyor> findByStorageRef8(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSurveyor> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageSurveyor> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageSurveyor> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageSurveyor> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSurveyor> findByCountryCode6(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageSurveyor> findByStorageRef9(String storageRef) {
        String sql = "SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM QNM.STORAGE_SURVEYOR WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

}
