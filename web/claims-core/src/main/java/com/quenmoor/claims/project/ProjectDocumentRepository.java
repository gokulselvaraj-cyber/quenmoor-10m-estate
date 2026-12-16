/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDocumentRepository - generated from the policy administration domain model; maintained by hand since 2003-07-24.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates project document for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2020-01-04
 */
@Repository
public class ProjectDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectDocument> MAPPER = (rs, row) -> {
        ProjectDocument entity = new ProjectDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public ProjectDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectDocument> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectDocument> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectDocument> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectDocument> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectDocument> findByCreatedBy(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectDocument> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectDocument> findByInsuredName(String insuredName) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectDocument> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectDocument> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectDocument> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectDocument> findByQuantity(int quantity) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectDocument> findByInsuredName2(String insuredName) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectDocument> findByQuantity2(int quantity) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectDocument> findByProjectRef(String projectRef) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectDocument> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectDocument> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectDocument> findByProjectRef2(String projectRef) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectDocument> findByRemarks(String remarks) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectDocument> findByRemarks2(String remarks) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectDocument> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM QNM.PROJECT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
