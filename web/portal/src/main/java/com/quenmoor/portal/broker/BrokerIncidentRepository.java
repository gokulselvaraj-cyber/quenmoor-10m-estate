/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerIncidentRepository - generated from the policy administration domain model; maintained by hand since 1996-07-11.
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
 * Component that reconciles broker incident after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1998-01-02
 */
@Repository
public class BrokerIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerIncident> MAPPER = (rs, row) -> {
        BrokerIncident entity = new BrokerIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public BrokerIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerIncident> findByStatusCode(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerIncident> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerIncident> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerIncident> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerIncident> findByCountryCode(String countryCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerIncident> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerIncident> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerIncident> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerIncident> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerIncident> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<BrokerIncident> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByCountryCode2(String countryCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerIncident> findByStatusCode2(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByStatusCode3(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<BrokerIncident> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerIncident> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerIncident> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerIncident> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerIncident> findByCountryCode3(String countryCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerIncident> findByStatusCode4(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerIncident> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByStatusCode5(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<BrokerIncident> findByBrokerRef9(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerIncident> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerIncident> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerIncident> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerIncident> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerIncident> findByStatusCode6(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByStatusCode7(String statusCode) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerIncident> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, BROKER_REF, CREATED_TS, EXPIRY_DATE, EFFECTIVE_DATE FROM QNM.BROKER_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
