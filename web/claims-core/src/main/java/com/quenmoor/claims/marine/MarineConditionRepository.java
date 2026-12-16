/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineConditionRepository - generated from the policy administration domain model; maintained by hand since 2004-06-22.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates marine condition once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2025-01-23
 */
@Repository
public class MarineConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCondition> MAPPER = (rs, row) -> {
        MarineCondition entity = new MarineCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public MarineConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCondition> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCondition> findByQuantity(int quantity) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<MarineCondition> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineCondition> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCondition> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCondition> findByQuantity2(int quantity) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCondition> findByMarineRef(String marineRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCondition> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCondition> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<MarineCondition> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<MarineCondition> findByCountryCode(String countryCode) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCondition> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCondition> findByConditionNo4(String conditionNo) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<MarineCondition> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCondition> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCondition> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCondition> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCondition> findByCountryCode2(String countryCode) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCondition> findByPerilCode(String perilCode) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineCondition> findByMarineRef2(String marineRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCondition> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineCondition> findByQuantity3(int quantity) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCondition> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCondition> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineCondition> findByConditionNo5(String conditionNo) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<MarineCondition> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCondition> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCondition> findByCountryCode3(String countryCode) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCondition> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCondition> findByQuantity4(int quantity) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCondition> findByConditionNo6(String conditionNo) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<MarineCondition> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCondition> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineCondition> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCondition> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCondition> findByMarineRef3(String marineRef) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCondition> findByCountryCode4(String countryCode) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCondition> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM QNM.MARINE_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
