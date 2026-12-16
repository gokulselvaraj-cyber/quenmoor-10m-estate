/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceBordereauRepository - generated from the policy administration domain model; maintained by hand since 2014-02-03.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens reinsurance bordereau so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2004-08-03
 */
@Repository
public class ReinsuranceBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceBordereau> MAPPER = (rs, row) -> {
        ReinsuranceBordereau entity = new ReinsuranceBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public ReinsuranceBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceBordereau> findByStatusCode(String statusCode) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceBordereau> findByCreatedBy(String createdBy) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceBordereau> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceBordereau> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceBordereau> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceBordereau> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceBordereau> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBordereau> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBordereau> findByBordereauNo(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<ReinsuranceBordereau> findByInsuredName(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceBordereau> findByInsuredName2(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceBordereau> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBordereau> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceBordereau> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBordereau> findByBordereauNo2(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<ReinsuranceBordereau> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBordereau> findByBordereauNo3(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<ReinsuranceBordereau> findByStatusCode2(String statusCode) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceBordereau> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBordereau> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceBordereau> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceBordereau> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT BORDEREAU_NO, REINSURANCE_REF, CREATED_BY, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.REINSURANCE_BORDEREAU WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
