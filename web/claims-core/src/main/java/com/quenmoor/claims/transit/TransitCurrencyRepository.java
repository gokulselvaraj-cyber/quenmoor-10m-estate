/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2024-05-24.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates transit currency for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2016-08-03
 */
@Repository
public class TransitCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitCurrency> MAPPER = (rs, row) -> {
        TransitCurrency entity = new TransitCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public TransitCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitCurrency> findByCargoClass(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCurrency> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<TransitCurrency> findByTransitRef(String transitRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCurrency> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCurrency> findByContainerCount(int containerCount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<TransitCurrency> findByPriority(int priority) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCurrency> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCurrency> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCurrency> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCurrency> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCurrency> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCurrency> findByTransitRef2(String transitRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCurrency> findByPriority2(int priority) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCurrency> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCurrency> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCurrency> findByTransitRef3(String transitRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCurrency> findByContainerCount2(int containerCount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitCurrency> findByTransitRef4(String transitRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCurrency> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitCurrency> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCurrency> findByTransitRef5(String transitRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCurrency> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitCurrency> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCurrency> findByPriority3(int priority) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCurrency> findByPriority4(int priority) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCurrency> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCurrency> findByCurrencyNo3(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<TransitCurrency> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCurrency> findByCurrencyNo4(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<TransitCurrency> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCurrency> findByPriority5(int priority) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCurrency> findByCurrencyNo5(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<TransitCurrency> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCurrency> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCurrency> findByContainerCount3(int containerCount) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitCurrency> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
