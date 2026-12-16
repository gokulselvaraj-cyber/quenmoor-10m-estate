/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2013-10-10.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives inland reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-07-23
 */
@Repository
public class InlandReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandReconciliation> MAPPER = (rs, row) -> {
        InlandReconciliation entity = new InlandReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public InlandReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandReconciliation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandReconciliation> findByContactEmail(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandReconciliation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandReconciliation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandReconciliation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandReconciliation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandReconciliation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandReconciliation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandReconciliation> findByLineCount(int lineCount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandReconciliation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<InlandReconciliation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandReconciliation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandReconciliation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM QNM.INLAND_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
