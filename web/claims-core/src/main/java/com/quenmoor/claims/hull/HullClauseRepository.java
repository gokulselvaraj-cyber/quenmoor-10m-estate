/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullClauseRepository - generated from the policy administration domain model; maintained by hand since 2021-10-19.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull clause for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2016-04-25
 */
@Repository
public class HullClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullClause> MAPPER = (rs, row) -> {
        HullClause entity = new HullClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public HullClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullClause> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullClause> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullClause> findByHullRef(String hullRef) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullClause> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullClause> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullClause> findByCreatedBy(String createdBy) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullClause> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullClause> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<HullClause> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullClause> findByHullRef2(String hullRef) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullClause> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullClause> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullClause> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullClause> findByVesselName(String vesselName) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullClause> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullClause> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CLAUSE_NO, HULL_REF, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING, LIEN_FLAG FROM QNM.HULL_CLAUSE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
