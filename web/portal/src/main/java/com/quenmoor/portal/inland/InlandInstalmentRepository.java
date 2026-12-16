/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2017-03-14.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts inland instalment for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2017-11-21
 */
@Repository
public class InlandInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandInstalment> MAPPER = (rs, row) -> {
        InlandInstalment entity = new InlandInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public InlandInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandInstalment> findByCountryCode(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findByLineCount(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByInsuredName(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findByLineCount2(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByLineCount3(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByInsuredName2(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findByLineCount4(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByStatusCode(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandInstalment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandInstalment> findByInsuredName3(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<InlandInstalment> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandInstalment> findByInsuredName4(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandInstalment> findByInsuredName5(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandInstalment> findByCountryCode2(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findByLineCount5(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<InlandInstalment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandInstalment> findByInsuredName6(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findByInsuredName7(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandInstalment> findByInlandRef(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInstalment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandInstalment> findByCountryCode3(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandInstalment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandInstalment> findByLineCount6(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByInlandRef2(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInstalment> findByCountryCode4(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandInstalment> findByInlandRef3(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInstalment> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandInstalment> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandInstalment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandInstalment> findByLineCount7(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByCountryCode5(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findByLineCount8(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandInstalment> findByLineCount9(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<InlandInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<InlandInstalment> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandInstalment> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandInstalment> findByInlandRef4(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInstalment> findByCountryCode6(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findByLineCount10(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByInlandRef5(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInstalment> findByInstalmentNo5(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<InlandInstalment> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandInstalment> findByCountryCode7(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandInstalment> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandInstalment> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandInstalment> findByInlandRef6(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInstalment> findByLineCount11(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByLineCount12(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandInstalment> findByInlandRef7(String inlandRef) {
        String sql = "SELECT INSTALMENT_NO, INLAND_REF, COUNTRY_CODE, SUM_INSURED, INSURED_NAME FROM QNM.INLAND_INSTALMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

}
