/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 2001-07-24.
 */
package com.quenmoor.portal.liability;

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
 * Component that loads liability retrocession ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2010-04-23
 */
@Repository
public class LiabilityRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityRetrocession> MAPPER = (rs, row) -> {
        LiabilityRetrocession entity = new LiabilityRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public LiabilityRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityRetrocession> findByQuantity(int quantity) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityRetrocession> findByContainerCount(int containerCount) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRetrocession> findByCargoClass(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityRetrocession> findByCreatedBy(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRetrocession> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityRetrocession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRetrocession> findByInsuredName(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityRetrocession> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRetrocession> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityRetrocession> findByQuantity2(int quantity) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityRetrocession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRetrocession> findByContainerCount2(int containerCount) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRetrocession> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityRetrocession> findByQuantity3(int quantity) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityRetrocession> findByInsuredName2(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityRetrocession> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityRetrocession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRetrocession> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityRetrocession> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRetrocession> findByQuantity4(int quantity) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityRetrocession> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<LiabilityRetrocession> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, LIABILITY_REF, CONTAINER_COUNT, SUM_INSURED, INSURED_NAME FROM QNM.LIABILITY_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
