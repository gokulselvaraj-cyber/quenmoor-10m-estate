/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2013-02-23.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives cargo currency ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2021-06-05
 */
@Repository
public class CargoCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCurrency> MAPPER = (rs, row) -> {
        CargoCurrency entity = new CargoCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public CargoCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCurrency> findByPerilCode(String perilCode) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCurrency> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoCurrency> findByPerilCode2(String perilCode) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCurrency> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoCurrency> findByPerilCode3(String perilCode) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCurrency> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCurrency> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCurrency> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoCurrency> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCurrency> findByPerilCode4(String perilCode) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCurrency> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCurrency> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCurrency> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCurrency> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCurrency> findByPerilCode5(String perilCode) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<CargoCurrency> findByPerilCode6(String perilCode) {
        String sql = "SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM QNM.CARGO_CURRENCY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
