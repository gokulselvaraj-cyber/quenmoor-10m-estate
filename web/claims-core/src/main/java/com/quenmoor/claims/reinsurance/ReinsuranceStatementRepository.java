/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceStatementRepository - generated from the policy administration domain model; maintained by hand since 2020-08-07.
 */
package com.quenmoor.claims.reinsurance;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves reinsurance statement ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2015-06-28
 */
@Repository
public class ReinsuranceStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceStatement> MAPPER = (rs, row) -> {
        ReinsuranceStatement entity = new ReinsuranceStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public ReinsuranceStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByInsuredName(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceStatement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByCountryCode(String countryCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceStatement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByInsuredName2(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findByStatementNo3(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceStatement> findByVesselName(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByCountryCode2(String countryCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceStatement> findByInsuredName3(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByStatusCode(String statusCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByStatementNo4(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findByVesselName2(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByStatementNo5(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByCountryCode3(String countryCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceStatement> findByStatusCode2(String statusCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceStatement> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByStatusCode3(String statusCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceStatement> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceStatement> findByVesselName3(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findByStatusCode4(String statusCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceStatement> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByInsuredName4(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findByVesselName4(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceStatement> findByStatementNo6(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByVesselName5(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findByStatementNo7(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceStatement> findByStatementNo8(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByVesselName6(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findByInsuredName5(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findByInsuredName6(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findByInsuredName7(String insuredName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findByStatementNo9(String statementNo) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<ReinsuranceStatement> findByCountryCode4(String countryCode) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceStatement> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceStatement> findByVesselName7(String vesselName) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceStatement> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceStatement> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM QNM.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
