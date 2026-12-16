/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandExcessRepository - generated from the policy administration domain model; maintained by hand since 2002-10-20.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts inland excess once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2010-07-22
 */
@Repository
public class InlandExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandExcess> MAPPER = (rs, row) -> {
        InlandExcess entity = new InlandExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public InlandExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandExcess> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExcess> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandExcess> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandExcess> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExcess> findByRemarks(String remarks) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandExcess> findByPriority(int priority) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExcess> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandExcess> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandExcess> findByInlandRef(String inlandRef) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExcess> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<InlandExcess> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandExcess> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExcess> findByRemarks2(String remarks) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandExcess> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandExcess> findByPriority2(int priority) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<InlandExcess> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExcess> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExcess> findByCountryCode(String countryCode) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExcess> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandExcess> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandExcess> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExcess> findByRemarks3(String remarks) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandExcess> findByRemarks4(String remarks) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<InlandExcess> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandExcess> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandExcess> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandExcess> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT EXCESS_NO, INLAND_REF, COUNTRY_CODE, REMARKS, BROKER_REF FROM QNM.INLAND_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
