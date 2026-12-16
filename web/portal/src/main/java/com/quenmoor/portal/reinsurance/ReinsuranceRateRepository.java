/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRateRepository - generated from the policy administration domain model; maintained by hand since 1998-05-17.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives reinsurance rate when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2013-01-06
 */
@Repository
public class ReinsuranceRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceRate> MAPPER = (rs, row) -> {
        ReinsuranceRate entity = new ReinsuranceRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public ReinsuranceRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceRate> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceRate> findByPerilCode(String perilCode) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceRate> findByCreatedBy(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRate> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceRate> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRate> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceRate> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByPerilCode2(String perilCode) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceRate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceRate> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRate> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceRate> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRate> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRate> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRate> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceRate> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceRate> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRate> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceRate> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRate> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceRate> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByPerilCode3(String perilCode) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ReinsuranceRate> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ReinsuranceRate> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRate> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ReinsuranceRate> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRate> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByCreatedBy7(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceRate> findByCreatedBy8(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByPerilCode4(String perilCode) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceRate> findByCreatedBy9(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByCancelledFlag10(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByCancelledFlag11(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRate> findByCreatedBy10(String createdBy) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, REINSURANCE_REF, EXPIRY_DATE, PERIL_CODE, CANCELLED_FLAG FROM QNM.REINSURANCE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

}
