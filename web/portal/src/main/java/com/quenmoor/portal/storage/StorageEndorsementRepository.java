/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2023-05-01.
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
 * Component that reconciles storage endorsement after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1999-02-12
 */
@Repository
public class StorageEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageEndorsement> MAPPER = (rs, row) -> {
        StorageEndorsement entity = new StorageEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public StorageEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageEndorsement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageEndorsement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageEndorsement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByStorageRef(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageEndorsement> findByPriority(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageEndorsement> findByStorageRef2(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageEndorsement> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageEndorsement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageEndorsement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageEndorsement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageEndorsement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageEndorsement> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByVesselName(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageEndorsement> findByPriority2(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageEndorsement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageEndorsement> findByVesselName2(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageEndorsement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageEndorsement> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageEndorsement> findByStorageRef3(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageEndorsement> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageEndorsement> findByStorageRef4(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageEndorsement> findByStorageRef5(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByPriority3(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageEndorsement> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageEndorsement> findByPriority4(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageEndorsement> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByStorageRef6(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageEndorsement> findByVesselName3(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageEndorsement> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<StorageEndorsement> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageEndorsement> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageEndorsement> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageEndorsement> findByStorageRef7(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByPriority5(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageEndorsement> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageEndorsement> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageEndorsement> findByStorageRef8(String storageRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageEndorsement> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM QNM.STORAGE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
