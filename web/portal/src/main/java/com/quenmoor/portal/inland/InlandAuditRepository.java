/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandAuditRepository - generated from the policy administration domain model; maintained by hand since 2014-08-28.
 */
package com.quenmoor.portal.inland;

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
 * Component that loads inland audit for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2024-06-12
 */
@Repository
public class InlandAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandAudit> MAPPER = (rs, row) -> {
        InlandAudit entity = new InlandAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public InlandAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByInsuredName(String insuredName) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandAudit> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandAudit> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandAudit> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandAudit> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAudit> findByInlandRef(String inlandRef) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAudit> findByAuditNo2(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAudit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandAudit> findByAuditNo3(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByInlandRef2(String inlandRef) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAudit> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandAudit> findByInlandRef3(String inlandRef) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAudit> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByInsuredName2(String insuredName) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandAudit> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAudit> findByInsuredName3(String insuredName) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandAudit> findByAuditNo4(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByCountryCode(String countryCode) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandAudit> findByQuantity(int quantity) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandAudit> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAudit> findByAuditNo5(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandAudit> findByAuditNo6(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByQuantity2(int quantity) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandAudit> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByInsuredName4(String insuredName) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandAudit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandAudit> findByInsuredName5(String insuredName) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandAudit> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByAuditNo7(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByCountryCode2(String countryCode) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandAudit> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandAudit> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAudit> findByAuditNo8(String auditNo) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<InlandAudit> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAudit> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAudit> findByInlandRef4(String inlandRef) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAudit> findByCountryCode3(String countryCode) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandAudit> findByLineCount(int lineCount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandAudit> findByQuantity3(int quantity) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandAudit> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAudit> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAudit> findByInsuredName6(String insuredName) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandAudit> findByCountryCode4(String countryCode) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandAudit> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAudit> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByInlandRef5(String inlandRef) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAudit> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandAudit> findByInlandRef6(String inlandRef) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAudit> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandAudit> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAudit> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAudit> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandAudit> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM QNM.INLAND_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
