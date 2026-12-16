/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCommissionRepository - generated from the policy administration domain model; maintained by hand since 2022-09-27.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates storage commission ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1998-09-12
 */
@Repository
public class StorageCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageCommission> MAPPER = (rs, row) -> {
        StorageCommission entity = new StorageCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public StorageCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageCommission> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageCommission> findByContainerCount(int containerCount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageCommission> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCommission> findByVesselName(String vesselName) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCommission> findByQuantity(int quantity) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCommission> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageCommission> findByStorageRef(String storageRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCommission> findByVesselName2(String vesselName) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCommission> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<StorageCommission> findByStorageRef2(String storageRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCommission> findByBrokerRef(String brokerRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageCommission> findByStatusCode(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCommission> findByStorageRef3(String storageRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCommission> findByStorageRef4(String storageRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCommission> findByStatusCode2(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCommission> findByVesselName3(String vesselName) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCommission> findByStatusCode3(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCommission> findByStorageRef5(String storageRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCommission> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageCommission> findByVesselName4(String vesselName) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCommission> findByStatusCode4(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCommission> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageCommission> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCommission> findByCommissionNo2(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<StorageCommission> findByStatusCode5(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCommission> findByQuantity2(int quantity) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCommission> findByStatusCode6(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCommission> findByCommissionNo3(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<StorageCommission> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCommission> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageCommission> findByContainerCount2(int containerCount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageCommission> findByStorageRef6(String storageRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCommission> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCommission> findByContainerCount3(int containerCount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageCommission> findByContainerCount4(int containerCount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageCommission> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageCommission> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageCommission> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageCommission> findByStatusCode7(String statusCode) {
        String sql = "SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM QNM.STORAGE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
