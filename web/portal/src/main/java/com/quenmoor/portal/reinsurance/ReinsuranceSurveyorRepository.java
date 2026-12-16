/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSurveyorRepository - generated from the policy administration domain model; maintained by hand since 1996-11-15.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on reinsurance surveyor for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-07-27
 */
@Repository
public class ReinsuranceSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceSurveyor> MAPPER = (rs, row) -> {
        ReinsuranceSurveyor entity = new ReinsuranceSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public ReinsuranceSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSurveyor> findByPriority(int priority) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceSurveyor> findByInsuredName(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceSurveyor> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSurveyor> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByInsuredName2(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceSurveyor> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSurveyor> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo4(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByStatusCode(String statusCode) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceSurveyor> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo5(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByStatusCode2(String statusCode) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceSurveyor> findByPriority2(int priority) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceSurveyor> findByPriority3(int priority) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceSurveyor> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSurveyor> findByInsuredName3(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo6(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByPriority4(int priority) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo7(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceSurveyor> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo8(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByInsuredName4(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceSurveyor> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSurveyor> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSurveyor> findBySurveyorNo9(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ReinsuranceSurveyor> findByStatusCode3(String statusCode) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceSurveyor> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceSurveyor> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSurveyor> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSurveyor> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSurveyor> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_SURVEYOR WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
