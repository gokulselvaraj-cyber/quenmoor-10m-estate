/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 1999-05-24.
 */
package com.quenmoor.portal.storage;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates storage retrocession for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2002-02-10
 */
@Repository
public class StorageRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageRetrocession> MAPPER = (rs, row) -> {
        StorageRetrocession entity = new StorageRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public StorageRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageRetrocession> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRetrocession> findByCreatedBy(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByCargoClass(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRetrocession> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRetrocession> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageRetrocession> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageRetrocession> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRetrocession> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<StorageRetrocession> findByStorageRef(String storageRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRetrocession> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageRetrocession> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRetrocession> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageRetrocession> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRetrocession> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRetrocession> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByQuantity(int quantity) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<StorageRetrocession> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByStorageRef2(String storageRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRetrocession> findByCreatedBy7(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRetrocession> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageRetrocession> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageRetrocession> findByRetrocessionNo3(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<StorageRetrocession> findByCargoClass4(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRetrocession> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageRetrocession> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByQuantity2(int quantity) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageRetrocession> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageRetrocession> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageRetrocession> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageRetrocession> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageRetrocession> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageRetrocession> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByCargoClass5(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRetrocession> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRetrocession> findByTreatyRef10(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRetrocession> findByRetrocessionNo4(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM QNM.STORAGE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

}
