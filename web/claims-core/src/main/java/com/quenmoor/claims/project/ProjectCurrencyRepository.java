/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2011-09-06.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses project currency when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2019-05-09
 */
@Repository
public class ProjectCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectCurrency> MAPPER = (rs, row) -> {
        ProjectCurrency entity = new ProjectCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public ProjectCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectCurrency> findByLineCount(int lineCount) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectCurrency> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectCurrency> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCurrency> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCurrency> findByProjectRef(String projectRef) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCurrency> findByCountryCode(String countryCode) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCurrency> findByCargoClass(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCurrency> findByRemarks(String remarks) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCurrency> findByQuantity(int quantity) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCurrency> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCurrency> findByQuantity2(int quantity) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCurrency> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCurrency> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCurrency> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCurrency> findByRemarks2(String remarks) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCurrency> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCurrency> findByVesselName(String vesselName) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectCurrency> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCurrency> findByRemarks3(String remarks) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCurrency> findByQuantity3(int quantity) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCurrency> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectCurrency> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCurrency> findByCountryCode2(String countryCode) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ProjectCurrency> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCurrency> findByLineCount2(int lineCount) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectCurrency> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectCurrency> findByProjectRef2(String projectRef) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCurrency> findByCountryCode3(String countryCode) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCurrency> findByRemarks4(String remarks) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ProjectCurrency> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CURRENCY_NO, PROJECT_REF, CARGO_CLASS, PORT_OF_DISCHARGE, QUANTITY FROM QNM.PROJECT_CURRENCY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
