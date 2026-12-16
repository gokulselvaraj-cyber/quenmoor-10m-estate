/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRenewalRepository - generated from the policy administration domain model; maintained by hand since 1998-06-18.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags liability renewal for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2014-02-06
 */
@Repository
public class LiabilityRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityRenewal> MAPPER = (rs, row) -> {
        LiabilityRenewal entity = new LiabilityRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public LiabilityRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityRenewal> findByStatusCode(String statusCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityRenewal> findByCountryCode(String countryCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityRenewal> findByRenewalNo(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<LiabilityRenewal> findByPriority(int priority) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityRenewal> findByRenewalNo2(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<LiabilityRenewal> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRenewal> findByCountryCode2(String countryCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityRenewal> findByCountryCode3(String countryCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityRenewal> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRenewal> findByContainerCount(int containerCount) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRenewal> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRenewal> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRenewal> findByRenewalNo3(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<LiabilityRenewal> findByPriority2(int priority) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityRenewal> findByContainerCount2(int containerCount) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRenewal> findByRenewalNo4(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<LiabilityRenewal> findByRenewalNo5(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<LiabilityRenewal> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRenewal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityRenewal> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityRenewal> findByContainerCount3(int containerCount) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRenewal> findByCountryCode4(String countryCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityRenewal> findByCountryCode5(String countryCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityRenewal> findByPriority3(int priority) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityRenewal> findByCountryCode6(String countryCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityRenewal> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRenewal> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRenewal> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityRenewal> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRenewal> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityRenewal> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRenewal> findByContainerCount4(int containerCount) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRenewal> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM QNM.LIABILITY_RENEWAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

}
