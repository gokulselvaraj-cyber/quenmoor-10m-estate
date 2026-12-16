/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceLedgerRepository - generated from the policy administration domain model; maintained by hand since 1999-09-13.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that reconciles reinsurance ledger for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1995-06-04
 */
@Repository
public class ReinsuranceLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceLedger> MAPPER = (rs, row) -> {
        ReinsuranceLedger entity = new ReinsuranceLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public ReinsuranceLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceLedger> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ReinsuranceLedger> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceLedger> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLedger> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceLedger> findByInsuredName(String insuredName) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceLedger> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLedger> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLedger> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLedger> findByInsuredName2(String insuredName) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceLedger> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLedger> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLedger> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLedger> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLedger> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLedger> findByCreatedBy(String createdBy) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceLedger> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLedger> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceLedger> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceLedger> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLedger> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceLedger> findByInsuredName3(String insuredName) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceLedger> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLedger> findByCreatedBy2(String createdBy) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceLedger> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceLedger> findByStatusCode(String statusCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceLedger> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ReinsuranceLedger> findByLedgerNo3(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ReinsuranceLedger> findByCreatedBy3(String createdBy) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceLedger> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLedger> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceLedger> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLedger> findByCreatedBy4(String createdBy) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceLedger> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceLedger> findByLedgerNo4(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ReinsuranceLedger> findByStatusCode2(String statusCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceLedger> findByStatusCode3(String statusCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceLedger> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceLedger> findByCreatedBy5(String createdBy) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceLedger> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceLedger> findByLedgerNo5(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<ReinsuranceLedger> findByStatusCode4(String statusCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceLedger> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT LEDGER_NO, REINSURANCE_REF, STATUS_CODE, CREATED_BY, PORT_OF_LOADING FROM QNM.REINSURANCE_LEDGER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
