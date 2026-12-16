/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerReferralRepository - generated from the policy administration domain model; maintained by hand since 2002-12-25.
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
 * Component that recalculates broker referral when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2004-05-27
 */
@Repository
public class BrokerReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerReferral> MAPPER = (rs, row) -> {
        BrokerReferral entity = new BrokerReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public BrokerReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerReferral> findByContactEmail(String contactEmail) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerReferral> findByBrokerRef(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReferral> findByCargoClass(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<BrokerReferral> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerReferral> findByLineCount(int lineCount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerReferral> findByStatusCode(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByStatusCode2(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerReferral> findByStatusCode3(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerReferral> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReferral> findByInsuredName(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<BrokerReferral> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerReferral> findByInsuredName2(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByStatusCode4(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByLineCount2(int lineCount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerReferral> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReferral> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerReferral> findByInsuredName3(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReferral> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerReferral> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerReferral> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerReferral> findByCargoClass2(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReferral> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerReferral> findByInsuredName4(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerReferral> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerReferral> findByCargoClass3(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByStatusCode5(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerReferral> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByStatusCode6(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByCargoClass4(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByContactEmail2(String contactEmail) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerReferral> findByInsuredName5(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByContactEmail3(String contactEmail) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerReferral> findByStatusCode7(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerReferral> findByStatusCode8(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByLineCount3(int lineCount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerReferral> findByStatusCode9(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerReferral> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByCargoClass5(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByReferralNo3(String referralNo) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<BrokerReferral> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReferral> findByInsuredName6(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReferral> findByCargoClass6(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByReferralNo4(String referralNo) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<BrokerReferral> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReferral> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerReferral> findByCargoClass7(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerReferral> findByStatusCode10(String statusCode) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerReferral> findByLineCount4(int lineCount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerReferral> findByInsuredName7(String insuredName) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerReferral> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerReferral> findByLineCount5(int lineCount) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerReferral> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReferral> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM QNM.BROKER_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
