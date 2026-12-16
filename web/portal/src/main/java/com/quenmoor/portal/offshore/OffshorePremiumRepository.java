/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePremiumRepository - generated from the policy administration domain model; maintained by hand since 2015-09-08.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles offshore premium for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1998-08-21
 */
@Repository
public class OffshorePremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshorePremium> MAPPER = (rs, row) -> {
        OffshorePremium entity = new OffshorePremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public OffshorePremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshorePremium> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshorePremium> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePremium> findByStatusCode(String statusCode) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshorePremium> findByStatusCode2(String statusCode) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshorePremium> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshorePremium> findByContactEmail(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshorePremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<OffshorePremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<OffshorePremium> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshorePremium> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshorePremium> findByQuantity(int quantity) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshorePremium> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshorePremium> findByPremiumNo3(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<OffshorePremium> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshorePremium> findByStatusCode3(String statusCode) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshorePremium> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshorePremium> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshorePremium> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshorePremium> findByCreatedBy(String createdBy) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshorePremium> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshorePremium> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshorePremium> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePremium> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshorePremium> findByQuantity2(int quantity) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshorePremium> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshorePremium> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM QNM.OFFSHORE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
