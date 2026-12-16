/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceExposureRepository - generated from the policy administration domain model; maintained by hand since 2014-07-06.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses reinsurance exposure for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2009-02-09
 */
@Repository
public class ReinsuranceExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceExposure> MAPPER = (rs, row) -> {
        ReinsuranceExposure entity = new ReinsuranceExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public ReinsuranceExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceExposure> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceExposure> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceExposure> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceExposure> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExposure> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExposure> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExposure> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceExposure> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExposure> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExposure> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExposure> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<ReinsuranceExposure> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceExposure> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceExposure> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExposure> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExposure> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExposure> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceExposure> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceExposure> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExposure> findByExposureNo2(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<ReinsuranceExposure> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceExposure> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceExposure> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExposure> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceExposure> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceExposure> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceExposure> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceExposure> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExposure> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExposure> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExposure> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceExposure> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceExposure> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceExposure> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceExposure> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM QNM.REINSURANCE_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

}
