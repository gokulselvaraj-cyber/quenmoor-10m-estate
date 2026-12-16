/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreHoldRepository - generated from the policy administration domain model; maintained by hand since 2012-11-10.
 */
package com.quenmoor.portal.offshore;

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
 * Component that recalculates offshore hold ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2025-04-06
 */
@Repository
public class OffshoreHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreHold> MAPPER = (rs, row) -> {
        OffshoreHold entity = new OffshoreHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public OffshoreHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreHold> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreHold> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreHold> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreHold> findByVesselName(String vesselName) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreHold> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreHold> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreHold> findByVoyageRef(String voyageRef) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreHold> findByLineCount2(int lineCount) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreHold> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreHold> findByVesselName2(String vesselName) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreHold> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreHold> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreHold> findByVesselName3(String vesselName) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreHold> findByVesselName4(String vesselName) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreHold> findByVesselName5(String vesselName) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreHold> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreHold> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<OffshoreHold> findByVesselName6(String vesselName) {
        String sql = "SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.OFFSHORE_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
