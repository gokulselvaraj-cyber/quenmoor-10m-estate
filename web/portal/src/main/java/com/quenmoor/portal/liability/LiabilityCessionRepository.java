/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityCessionRepository - generated from the policy administration domain model; maintained by hand since 2021-01-03.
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
 * Component that posts liability cession for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1994-10-06
 */
@Repository
public class LiabilityCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityCession> MAPPER = (rs, row) -> {
        LiabilityCession entity = new LiabilityCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public LiabilityCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityCession> findByPriority(int priority) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCession> findByPriority2(int priority) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCession> findByContactEmail(String contactEmail) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityCession> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<LiabilityCession> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityCession> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCession> findByPriority3(int priority) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCession> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityCession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCession> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCession> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityCession> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityCession> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityCession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCession> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCession> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityCession> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityCession> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCession> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCession> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<LiabilityCession> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCession> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityCession> findByPriority4(int priority) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCession> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityCession> findByPriority5(int priority) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCession> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, LIABILITY_REF, PRIORITY, BROKER_REF, CONTACT_EMAIL FROM QNM.LIABILITY_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
