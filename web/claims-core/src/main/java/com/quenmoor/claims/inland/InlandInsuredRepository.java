/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandInsuredRepository - generated from the policy administration domain model; maintained by hand since 2002-01-20.
 */
package com.quenmoor.claims.inland;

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
 * Component that screens inland insured once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2021-06-28
 */
@Repository
public class InlandInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandInsured> MAPPER = (rs, row) -> {
        InlandInsured entity = new InlandInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public InlandInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandInsured> findByPriority(int priority) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandInsured> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandInsured> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandInsured> findByInlandRef(String inlandRef) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandInsured> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandInsured> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandInsured> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandInsured> findByPriority2(int priority) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandInsured> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandInsured> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandInsured> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandInsured> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandInsured> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandInsured> findByPriority3(int priority) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandInsured> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandInsured> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandInsured> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandInsured> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandInsured> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandInsured> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandInsured> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INSURED_NO, INLAND_REF, PRIORITY, SETTLEMENT_DATE, CREATED_TS FROM QNM.INLAND_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
