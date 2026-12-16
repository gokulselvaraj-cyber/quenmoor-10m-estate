/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2015-11-23.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles project accumulation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2009-12-02
 */
@Repository
public class ProjectAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectAccumulation> MAPPER = (rs, row) -> {
        ProjectAccumulation entity = new ProjectAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public ProjectAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectAccumulation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectAccumulation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectAccumulation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectAccumulation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectAccumulation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectAccumulation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectAccumulation> findByPriority(int priority) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectAccumulation> findByCountryCode(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectAccumulation> findByProjectRef(String projectRef) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectAccumulation> findByProjectRef2(String projectRef) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectAccumulation> findByPriority2(int priority) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectAccumulation> findByProjectRef3(String projectRef) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectAccumulation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, PROJECT_REF, GROSS_AMOUNT, PRIORITY, TREATY_REF FROM QNM.PROJECT_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
