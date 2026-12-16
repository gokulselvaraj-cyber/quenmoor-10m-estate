/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2003-07-20.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates broker currency for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2004-09-18
 */
@Repository
public class BrokerCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerCurrency> MAPPER = (rs, row) -> {
        BrokerCurrency entity = new BrokerCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public BrokerCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerCurrency> findByQuantity(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByQuantity2(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByQuantity3(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByQuantity4(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByQuantity5(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<BrokerCurrency> findByCargoClass(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<BrokerCurrency> findByQuantity6(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByQuantity7(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCurrency> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByQuantity8(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findByCurrencyNo3(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<BrokerCurrency> findByQuantity9(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerCurrency> findByQuantity10(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByCurrencyNo4(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<BrokerCurrency> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCurrency> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCurrency> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByQuantity11(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByCargoClass7(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByCargoClass8(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByQuantity12(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerCurrency> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerCurrency> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findByCurrencyNo5(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<BrokerCurrency> findByQuantity13(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByCargoClass9(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByQuantity14(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByQuantity15(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCurrency> findByCargoClass10(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCurrency> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCurrency> findByQuantity16(int quantity) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCurrency> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerCurrency> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerCurrency> findByTaxAmount8(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerCurrency> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM QNM.BROKER_CURRENCY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
