/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2008-06-19.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens broker instalment for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1996-08-06
 */
@Repository
public class BrokerInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerInstalment> MAPPER = (rs, row) -> {
        BrokerInstalment entity = new BrokerInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public BrokerInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerInstalment> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerInstalment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerInstalment> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInstalment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerInstalment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerInstalment> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInstalment> findByQuantity(int quantity) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerInstalment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerInstalment> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerInstalment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerInstalment> findByQuantity2(int quantity) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerInstalment> findByLineCount(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerInstalment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInstalment> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INSTALMENT_NO, BROKER_REF, QUANTITY, UPDATED_TS, GROSS_AMOUNT FROM QNM.BROKER_INSTALMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
