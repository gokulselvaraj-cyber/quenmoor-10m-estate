/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRateRepository - generated from the policy administration domain model; maintained by hand since 1994-12-24.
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
 * Component that screens inland rate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2018-03-08
 */
@Repository
public class InlandRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandRate> MAPPER = (rs, row) -> {
        InlandRate entity = new InlandRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public InlandRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandRate> findByPriority(int priority) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandRate> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandRate> findByPerilCode(String perilCode) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRate> findByPerilCode2(String perilCode) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRate> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandRate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRate> findByPerilCode3(String perilCode) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRate> findByPriority2(int priority) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandRate> findByPriority3(int priority) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandRate> findByPerilCode4(String perilCode) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRate> findByPriority4(int priority) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandRate> findByInsuredName(String insuredName) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRate> findByContactEmail(String contactEmail) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandRate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRate> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandRate> findByPriority5(int priority) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandRate> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRate> findByPerilCode5(String perilCode) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRate> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRate> findByPerilCode6(String perilCode) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRate> findByInsuredName2(String insuredName) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRate> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<InlandRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<InlandRate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandRate> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<InlandRate> findByInsuredName3(String insuredName) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRate> findByInlandRef(String inlandRef) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRate> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRate> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRate> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, INLAND_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PRIORITY FROM QNM.INLAND_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
