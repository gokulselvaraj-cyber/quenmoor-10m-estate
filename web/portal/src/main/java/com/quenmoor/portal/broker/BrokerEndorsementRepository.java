/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2017-03-09.
 */
package com.quenmoor.portal.broker;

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
 * Component that extracts broker endorsement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2003-01-04
 */
@Repository
public class BrokerEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerEndorsement> MAPPER = (rs, row) -> {
        BrokerEndorsement entity = new BrokerEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public BrokerEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<BrokerEndorsement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerEndorsement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerEndorsement> findByQuantity(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerEndorsement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerEndorsement> findByCreatedBy(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<BrokerEndorsement> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerEndorsement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerEndorsement> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerEndorsement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerEndorsement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerEndorsement> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerEndorsement> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerEndorsement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<BrokerEndorsement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerEndorsement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerEndorsement> findByEndorsementNo4(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<BrokerEndorsement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerEndorsement> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerEndorsement> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerEndorsement> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerEndorsement> findByCreatedBy3(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerEndorsement> findByEndorsementNo5(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<BrokerEndorsement> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerEndorsement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerEndorsement> findByQuantity2(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerEndorsement> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerEndorsement> findByEndorsementNo6(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<BrokerEndorsement> findByQuantity3(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerEndorsement> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerEndorsement> findByCreatedBy4(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerEndorsement> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerEndorsement> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerEndorsement> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerEndorsement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerEndorsement> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerEndorsement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerEndorsement> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerEndorsement> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerEndorsement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerEndorsement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerEndorsement> findByQuantity4(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerEndorsement> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerEndorsement> findByCreatedBy5(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerEndorsement> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerEndorsement> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, BROKER_REF, EFFECTIVE_DATE, CURRENCY_CODE, GROSS_AMOUNT FROM QNM.BROKER_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
