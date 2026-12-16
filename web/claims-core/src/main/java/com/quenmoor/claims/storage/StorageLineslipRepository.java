/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLineslipRepository - generated from the policy administration domain model; maintained by hand since 2021-07-17.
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
 * Component that reports on storage lineslip once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2000-12-03
 */
@Repository
public class StorageLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageLineslip> MAPPER = (rs, row) -> {
        StorageLineslip entity = new StorageLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public StorageLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageLineslip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLineslip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLineslip> findByPriority(int priority) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageLineslip> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLineslip> findByLineCount(int lineCount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageLineslip> findByLineCount2(int lineCount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageLineslip> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageLineslip> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLineslip> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageLineslip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLineslip> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLineslip> findByPriority2(int priority) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageLineslip> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageLineslip> findByPriority3(int priority) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageLineslip> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageLineslip> findByStorageRef(String storageRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageLineslip> findByStorageRef2(String storageRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageLineslip> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<StorageLineslip> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageLineslip> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByPriority4(int priority) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageLineslip> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLineslip> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageLineslip> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByStorageRef3(String storageRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageLineslip> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageLineslip> findByStorageRef4(String storageRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageLineslip> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLineslip> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLineslip> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageLineslip> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageLineslip> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageLineslip> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageLineslip> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLineslip> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageLineslip> findByStorageRef5(String storageRef) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageLineslip> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageLineslip> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<StorageLineslip> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLineslip> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, STORAGE_REF, TAX_AMOUNT, CREATED_TS, RATE_PCT FROM QNM.STORAGE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
