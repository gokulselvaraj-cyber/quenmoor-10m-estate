/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectLedgerRepository - generated from the policy administration domain model; maintained by hand since 2019-10-28.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates project ledger for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2005-04-18
 */
@Repository
public class ProjectLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectLedger> MAPPER = (rs, row) -> {
        ProjectLedger entity = new ProjectLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public ProjectLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectLedger> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLedger> findByPriority(int priority) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLedger> findByRemarks(String remarks) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectLedger> findByLineCount(int lineCount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ProjectLedger> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectLedger> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLedger> findByRemarks2(String remarks) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectLedger> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectLedger> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectLedger> findByProjectRef(String projectRef) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ProjectLedger> findByPriority2(int priority) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLedger> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLedger> findByLineCount2(int lineCount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLedger> findByRemarks3(String remarks) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectLedger> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectLedger> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectLedger> findByCargoClass(String cargoClass) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLedger> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectLedger> findByLineCount3(int lineCount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLedger> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLedger> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLedger> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectLedger> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLedger> findByCreatedBy(String createdBy) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectLedger> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLedger> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectLedger> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLedger> findByLineCount4(int lineCount) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLedger> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM QNM.PROJECT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
