/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPremiumRepository - generated from the policy administration domain model; maintained by hand since 2011-04-28.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on inland premium when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2019-08-16
 */
@Repository
public class InlandPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandPremium> MAPPER = (rs, row) -> {
        InlandPremium entity = new InlandPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public InlandPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandPremium> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPremium> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandPremium> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandPremium> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandPremium> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandPremium> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPremium> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPremium> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandPremium> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandPremium> findByInlandRef(String inlandRef) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPremium> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandPremium> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPremium> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<InlandPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<InlandPremium> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPremium> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPremium> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM QNM.INLAND_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
