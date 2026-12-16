/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreReferralRepository - generated from the policy administration domain model; maintained by hand since 1997-02-16.
 */
package com.quenmoor.portal.offshore;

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
 * Component that extracts offshore referral for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1997-07-02
 */
@Repository
public class OffshoreReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreReferral> MAPPER = (rs, row) -> {
        OffshoreReferral entity = new OffshoreReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public OffshoreReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreReferral> findByPriority(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreReferral> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreReferral> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByReferralNo3(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReferral> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByPriority2(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReferral> findByPriority3(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByCountryCode(String countryCode) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreReferral> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreReferral> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByInsuredName(String insuredName) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreReferral> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByCountryCode2(String countryCode) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreReferral> findByContainerCount(int containerCount) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreReferral> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByPriority4(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshoreReferral> findByInsuredName2(String insuredName) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreReferral> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByCountryCode3(String countryCode) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreReferral> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreReferral> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReferral> findByPriority5(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByContainerCount2(int containerCount) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreReferral> findByReferralNo4(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByCountryCode4(String countryCode) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreReferral> findByReferralNo5(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByCountryCode5(String countryCode) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreReferral> findByInsuredName3(String insuredName) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreReferral> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByBrokerRef(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReferral> findByCountryCode6(String countryCode) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreReferral> findByContainerCount3(int containerCount) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreReferral> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreReferral> findByInsuredName4(String insuredName) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreReferral> findByRatePct9(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReferral> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreReferral> findByInsuredName5(String insuredName) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreReferral> findByInsuredName6(String insuredName) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreReferral> findByReferralNo6(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReferral> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreReferral> findByOffshoreRef6(String offshoreRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReferral> findByPriority6(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByContainerCount4(int containerCount) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreReferral> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReferral> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreReferral> findByContainerCount5(int containerCount) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreReferral> findByPriority7(int priority) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreReferral> findByReferralNo7(String referralNo) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<OffshoreReferral> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, RESERVE_AMOUNT, PRIORITY FROM QNM.OFFSHORE_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
