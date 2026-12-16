/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2019-02-26.
 */
package com.quenmoor.portal.marine;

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
 * Component that loads marine recovery when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2001-08-22
 */
@Repository
public class MarineRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineRecovery> MAPPER = (rs, row) -> {
        MarineRecovery entity = new MarineRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public MarineRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineRecovery> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRecovery> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRecovery> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRecovery> findByContainerCount(int containerCount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineRecovery> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<MarineRecovery> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineRecovery> findByRemarks(String remarks) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRecovery> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRecovery> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRecovery> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRecovery> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRecovery> findByRemarks2(String remarks) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRecovery> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRecovery> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRecovery> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRecovery> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineRecovery> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRecovery> findByRemarks3(String remarks) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRecovery> findByContainerCount2(int containerCount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineRecovery> findByContainerCount3(int containerCount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineRecovery> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineRecovery> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineRecovery> findByMarineRef(String marineRef) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRecovery> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRecovery> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRecovery> findByContainerCount4(int containerCount) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineRecovery> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByCreatedBy7(String createdBy) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRecovery> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineRecovery> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM QNM.MARINE_RECOVERY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
