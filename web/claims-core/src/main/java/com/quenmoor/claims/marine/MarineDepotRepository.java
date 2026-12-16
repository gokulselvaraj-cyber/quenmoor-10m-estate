/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineDepotRepository - generated from the policy administration domain model; maintained by hand since 2000-03-08.
 */
package com.quenmoor.claims.marine;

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
 * Component that reports on marine depot when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2022-06-27
 */
@Repository
public class MarineDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineDepot> MAPPER = (rs, row) -> {
        MarineDepot entity = new MarineDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public MarineDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineDepot> findByContactEmail(String contactEmail) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineDepot> findByMarineRef(String marineRef) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDepot> findByCreatedBy(String createdBy) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDepot> findByContactEmail2(String contactEmail) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineDepot> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineDepot> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDepot> findByPriority(int priority) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDepot> findByLineCount(int lineCount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineDepot> findByPriority2(int priority) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDepot> findByPriority3(int priority) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDepot> findByContainerCount(int containerCount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineDepot> findByContactEmail3(String contactEmail) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineDepot> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineDepot> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineDepot> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineDepot> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineDepot> findByLineCount2(int lineCount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineDepot> findByContainerCount2(int containerCount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineDepot> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineDepot> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineDepot> findByPriority4(int priority) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDepot> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineDepot> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineDepot> findByVesselName(String vesselName) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineDepot> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineDepot> findByVesselName2(String vesselName) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineDepot> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineDepot> findByLineCount3(int lineCount) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineDepot> findByCreatedBy2(String createdBy) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDepot> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDepot> findByPriority5(int priority) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDepot> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDepot> findByCreatedBy3(String createdBy) {
        String sql = "SELECT DEPOT_NO, MARINE_REF, CREATED_BY, BROKER_REF, CONTAINER_COUNT FROM QNM.MARINE_DEPOT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
