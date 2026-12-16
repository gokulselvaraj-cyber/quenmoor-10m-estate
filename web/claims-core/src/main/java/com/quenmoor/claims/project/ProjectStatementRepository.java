/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectStatementRepository - generated from the policy administration domain model; maintained by hand since 2021-04-26.
 */
package com.quenmoor.claims.project;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles project statement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2000-05-25
 */
@Repository
public class ProjectStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectStatement> MAPPER = (rs, row) -> {
        ProjectStatement entity = new ProjectStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public ProjectStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectStatement> findByStatusCode(String statusCode) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectStatement> findByCargoClass(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectStatement> findByLineCount(int lineCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectStatement> findByLineCount2(int lineCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectStatement> findByContainerCount(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByContainerCount2(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByContainerCount3(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectStatement> findByProjectRef(String projectRef) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectStatement> findByLineCount3(int lineCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectStatement> findByVesselName(String vesselName) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectStatement> findByContainerCount4(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectStatement> findByProjectRef2(String projectRef) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectStatement> findByContainerCount5(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByStatusCode2(String statusCode) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectStatement> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectStatement> findByLineCount4(int lineCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectStatement> findByVesselName2(String vesselName) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectStatement> findByContainerCount6(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByContainerCount7(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByProjectRef3(String projectRef) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectStatement> findByContainerCount8(int containerCount) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectStatement> findByStatusCode3(String statusCode) {
        String sql = "SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.PROJECT_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
