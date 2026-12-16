/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandClauseRepository - generated from the policy administration domain model; maintained by hand since 2002-07-13.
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
 * Component that screens inland clause for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2017-10-06
 */
@Repository
public class InlandClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandClause> MAPPER = (rs, row) -> {
        InlandClause entity = new InlandClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public InlandClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<InlandClause> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClause> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandClause> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandClause> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClause> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandClause> findByClauseNo2(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<InlandClause> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandClause> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandClause> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandClause> findByInlandRef(String inlandRef) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClause> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClause> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, INLAND_REF, EXPIRY_DATE, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.INLAND_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
