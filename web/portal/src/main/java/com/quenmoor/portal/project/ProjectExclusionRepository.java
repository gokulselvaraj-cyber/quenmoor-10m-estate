/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectExclusionRepository - generated from the policy administration domain model; maintained by hand since 2002-11-26.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves project exclusion once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2015-03-08
 */
@Repository
public class ProjectExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectExclusion> MAPPER = (rs, row) -> {
        ProjectExclusion entity = new ProjectExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public ProjectExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectExclusion> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectExclusion> findByLineCount(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectExclusion> findByProjectRef(String projectRef) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectExclusion> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ProjectExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ProjectExclusion> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectExclusion> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectExclusion> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectExclusion> findByVesselName(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectExclusion> findByProjectRef2(String projectRef) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ProjectExclusion> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectExclusion> findByVesselName2(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectExclusion> findByVesselName3(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectExclusion> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectExclusion> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectExclusion> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectExclusion> findByExclusionNo4(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ProjectExclusion> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectExclusion> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM QNM.PROJECT_EXCLUSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
