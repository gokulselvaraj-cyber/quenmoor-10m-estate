/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCarrierRepository - generated from the policy administration domain model; maintained by hand since 2003-12-24.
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
 * Component that recalculates storage carrier for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2014-01-22
 */
@Repository
public class StorageCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageCarrier> MAPPER = (rs, row) -> {
        StorageCarrier entity = new StorageCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public StorageCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageCarrier> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageCarrier> findByRemarks(String remarks) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageCarrier> findByRemarks2(String remarks) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageCarrier> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCarrier> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCarrier> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCarrier> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCarrier> findByRemarks3(String remarks) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageCarrier> findByInsuredName2(String insuredName) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<StorageCarrier> findByInsuredName3(String insuredName) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageCarrier> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<StorageCarrier> findByCreatedBy(String createdBy) {
        String sql = "SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM QNM.STORAGE_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
