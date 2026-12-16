/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePerilRepository - generated from the policy administration domain model; maintained by hand since 1994-02-23.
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
 * Component that reverses marine peril so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2018-09-23
 */
@Repository
public class MarinePerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarinePeril> MAPPER = (rs, row) -> {
        MarinePeril entity = new MarinePeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public MarinePerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarinePeril> findByMarineRef(String marineRef) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<MarinePeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<MarinePeril> findByVesselName(String vesselName) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePeril> findByMarineRef2(String marineRef) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePeril> findByPriority(int priority) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarinePeril> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePeril> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePeril> findByLineCount(int lineCount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarinePeril> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePeril> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarinePeril> findByMarineRef3(String marineRef) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePeril> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePeril> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarinePeril> findByVesselName2(String vesselName) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePeril> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarinePeril> findByVesselName3(String vesselName) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePeril> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarinePeril> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarinePeril> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePeril> findByPriority2(int priority) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarinePeril> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarinePeril> findByMarineRef4(String marineRef) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePeril> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePeril> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePeril> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePeril> findByLineCount2(int lineCount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarinePeril> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePeril> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarinePeril> findByPriority3(int priority) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarinePeril> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePeril> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePeril> findByVesselName4(String vesselName) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePeril> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM QNM.MARINE_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
