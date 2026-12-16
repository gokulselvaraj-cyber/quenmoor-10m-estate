/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRenewalRepository - generated from the policy administration domain model; maintained by hand since 2008-05-18.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives offshore renewal for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2025-07-15
 */
@Repository
public class OffshoreRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreRenewal> MAPPER = (rs, row) -> {
        OffshoreRenewal entity = new OffshoreRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public OffshoreRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreRenewal> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreRenewal> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreRenewal> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreRenewal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreRenewal> findByPriority(int priority) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreRenewal> findByLineCount(int lineCount) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreRenewal> findByCreatedBy(String createdBy) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreRenewal> findByRenewalNo(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<OffshoreRenewal> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreRenewal> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreRenewal> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreRenewal> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreRenewal> findByPriority2(int priority) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreRenewal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreRenewal> findByRenewalNo2(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM QNM.OFFSHORE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

}
