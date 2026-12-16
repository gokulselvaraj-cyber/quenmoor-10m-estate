/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2020-09-05.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives broker deductible for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2016-03-28
 */
@Repository
public class BrokerDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerDeductible> MAPPER = (rs, row) -> {
        BrokerDeductible entity = new BrokerDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public BrokerDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerDeductible> findByTreatyRef(String treatyRef) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDeductible> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDeductible> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerDeductible> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDeductible> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerDeductible> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerDeductible> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerDeductible> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDeductible> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerDeductible> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerDeductible> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDeductible> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerDeductible> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerDeductible> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerDeductible> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerDeductible> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerDeductible> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDeductible> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM QNM.BROKER_DEDUCTIBLE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
