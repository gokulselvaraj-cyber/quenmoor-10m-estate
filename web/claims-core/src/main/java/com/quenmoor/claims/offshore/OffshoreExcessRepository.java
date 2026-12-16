/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreExcessRepository - generated from the policy administration domain model; maintained by hand since 1998-03-11.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts offshore excess so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2013-05-12
 */
@Repository
public class OffshoreExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreExcess> MAPPER = (rs, row) -> {
        OffshoreExcess entity = new OffshoreExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public OffshoreExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreExcess> findByContainerCount(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findByVoyageRef(String voyageRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreExcess> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreExcess> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreExcess> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExcess> findByContainerCount2(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findByLineCount(int lineCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreExcess> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExcess> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<OffshoreExcess> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExcess> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreExcess> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreExcess> findByContainerCount3(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreExcess> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreExcess> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<OffshoreExcess> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExcess> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExcess> findByContainerCount4(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<OffshoreExcess> findByContainerCount5(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExcess> findByContainerCount6(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findByContainerCount7(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExcess> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExcess> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreExcess> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExcess> findByContainerCount8(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findByLineCount2(int lineCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreExcess> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExcess> findByContainerCount9(int containerCount) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreExcess> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreExcess> findByVesselName(String vesselName) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreExcess> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM QNM.OFFSHORE_EXCESS WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
