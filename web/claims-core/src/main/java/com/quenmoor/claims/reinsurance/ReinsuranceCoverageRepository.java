/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCoverageRepository - generated from the policy administration domain model; maintained by hand since 2019-02-03.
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
 * Component that extracts reinsurance coverage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1994-11-23
 */
@Repository
public class ReinsuranceCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceCoverage> MAPPER = (rs, row) -> {
        ReinsuranceCoverage entity = new ReinsuranceCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public ReinsuranceCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceCoverage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCoverage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCoverage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceCoverage> findByQuantity(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCoverage> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCoverage> findByQuantity2(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findByCreatedBy(String createdBy) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCoverage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceCoverage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceCoverage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<ReinsuranceCoverage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCoverage> findByQuantity3(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findByQuantity4(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCoverage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCoverage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCoverage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCoverage> findByPriority(int priority) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCoverage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCoverage> findByQuantity5(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCoverage> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCoverage> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCoverage> findByCreatedBy2(String createdBy) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCoverage> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCoverage> findByStatusCode(String statusCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCoverage> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceCoverage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCoverage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCoverage> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCoverage> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCoverage> findByCreatedBy3(String createdBy) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCoverage> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCoverage> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceCoverage> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceCoverage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCoverage> findByStatusCode2(String statusCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCoverage> findByQuantity6(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findByStatusCode3(String statusCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCoverage> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCoverage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCoverage> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCoverage> findByQuantity7(int quantity) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCoverage> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCoverage> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCoverage> findByCreatedBy4(String createdBy) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCoverage> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCoverage> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCoverage> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
