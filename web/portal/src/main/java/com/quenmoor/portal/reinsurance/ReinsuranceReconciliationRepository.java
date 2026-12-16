/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2017-03-03.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance reconciliation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-10-24
 */
@Repository
public class ReinsuranceReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceReconciliation> MAPPER = (rs, row) -> {
        ReinsuranceReconciliation entity = new ReinsuranceReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public ReinsuranceReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceReconciliation> findByLineCount(int lineCount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceReconciliation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceReconciliation> findByStatusCode(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceReconciliation> findByInsuredName(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceReconciliation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<ReinsuranceReconciliation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceReconciliation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceReconciliation> findByStatusCode2(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceReconciliation> findByPerilCode(String perilCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReconciliation> findByLineCount2(int lineCount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceReconciliation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceReconciliation> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceReconciliation> findByPerilCode2(String perilCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceReconciliation> findByStatusCode3(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceReconciliation> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceReconciliation> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReconciliation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceReconciliation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReconciliation> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceReconciliation> findByLineCount3(int lineCount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceReconciliation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, REINSURANCE_REF, INSURED_NAME, GROSS_AMOUNT, UPDATED_TS FROM QNM.REINSURANCE_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
