/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2014-08-01.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on transit accumulation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2022-10-06
 */
@Repository
public class TransitAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitAccumulation> MAPPER = (rs, row) -> {
        TransitAccumulation entity = new TransitAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public TransitAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitAccumulation> findByRemarks(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitAccumulation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitAccumulation> findByRemarks2(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitAccumulation> findByTransitRef(String transitRef) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAccumulation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<TransitAccumulation> findByLineCount(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<TransitAccumulation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<TransitAccumulation> findByCountryCode(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitAccumulation> findByRemarks3(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitAccumulation> findByLineCount2(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitAccumulation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<TransitAccumulation> findByTransitRef2(String transitRef) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAccumulation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByRemarks4(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitAccumulation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitAccumulation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByLineCount3(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitAccumulation> findByCountryCode2(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitAccumulation> findByCountryCode3(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitAccumulation> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByTransitRef3(String transitRef) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAccumulation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitAccumulation> findByReserveAmount8(BigDecimal reserveAmount) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAccumulation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitAccumulation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM QNM.TRANSIT_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
