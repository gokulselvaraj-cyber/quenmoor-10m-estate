/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCommissionRepository - generated from the policy administration domain model; maintained by hand since 2025-04-17.
 */
package com.quenmoor.claims.broker;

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
 * Component that re-rates broker commission before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-03-18
 */
@Repository
public class BrokerCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerCommission> MAPPER = (rs, row) -> {
        BrokerCommission entity = new BrokerCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public BrokerCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerCommission> findByCreatedBy(String createdBy) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCommission> findByRemarks(String remarks) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<BrokerCommission> findByPriority(int priority) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerCommission> findByBrokerRef(String brokerRef) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCommission> findByCargoClass(String cargoClass) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCommission> findByCreatedBy2(String createdBy) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCommission> findByPriority2(int priority) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerCommission> findByCreatedBy3(String createdBy) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCommission> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCommission> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCommission> findByCargoClass2(String cargoClass) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCommission> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerCommission> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.BROKER_COMMISSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
