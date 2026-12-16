/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCurrencyRepository - generated from the policy administration domain model; maintained by hand since 1996-09-19.
 */
package com.quenmoor.claims.hull;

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
 * Component that allocates hull currency so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2020-03-24
 */
@Repository
public class HullCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullCurrency> MAPPER = (rs, row) -> {
        HullCurrency entity = new HullCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public HullCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullCurrency> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCurrency> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCurrency> findByQuantity(int quantity) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCurrency> findByQuantity2(int quantity) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCurrency> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullCurrency> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCurrency> findByVesselName(String vesselName) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullCurrency> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCurrency> findByQuantity3(int quantity) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCurrency> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCurrency> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCurrency> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCurrency> findByCargoClass(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCurrency> findByQuantity4(int quantity) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCurrency> findByVesselName2(String vesselName) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<HullCurrency> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCurrency> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCurrency> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCurrency> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCurrency> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCurrency> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCurrency> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCurrency> findByQuantity5(int quantity) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCurrency> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCurrency> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCurrency> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCurrency> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<HullCurrency> findByCreatedBy(String createdBy) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCurrency> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCurrency> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCurrency> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCurrency> findByVesselName3(String vesselName) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullCurrency> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCurrency> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCurrency> findByHullRef(String hullRef) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCurrency> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCurrency> findByHullRef2(String hullRef) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCurrency> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, HULL_REF, GROSS_AMOUNT, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.HULL_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
