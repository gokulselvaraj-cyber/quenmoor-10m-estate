/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoQuoteRepository - generated from the policy administration domain model; maintained by hand since 2012-10-28.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses cargo quote for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2016-02-25
 */
@Repository
public class CargoQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoQuote> MAPPER = (rs, row) -> {
        CargoQuote entity = new CargoQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public CargoQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoQuote> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<CargoQuote> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoQuote> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoQuote> findByCountryCode(String countryCode) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoQuote> findByContainerCount(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByCountryCode2(String countryCode) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoQuote> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByContainerCount2(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByCargoRef(String cargoRef) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoQuote> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<CargoQuote> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByContainerCount3(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByContainerCount4(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoQuote> findByCargoRef2(String cargoRef) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoQuote> findByContainerCount5(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByContainerCount6(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByTaxAmount8(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoQuote> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByContainerCount7(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByTaxAmount9(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByTaxAmount10(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoQuote> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoQuote> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoQuote> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoQuote> findByTaxAmount11(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<CargoQuote> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoQuote> findByEffectiveDate10(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByEffectiveDate11(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoQuote> findByContainerCount8(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoQuote> findByTaxAmount12(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoQuote> findByContainerCount9(int containerCount) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoQuote> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM QNM.CARGO_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
