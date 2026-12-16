/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2012-06-02.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses project endorsement after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2016-12-20
 */
@Repository
public class ProjectEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectEndorsement> MAPPER = (rs, row) -> {
        ProjectEndorsement entity = new ProjectEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public ProjectEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectEndorsement> findByQuantity(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectEndorsement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectEndorsement> findByStatusCode(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectEndorsement> findByStatusCode2(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectEndorsement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectEndorsement> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectEndorsement> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectEndorsement> findByProjectRef(String projectRef) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectEndorsement> findByStatusCode3(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectEndorsement> findByProjectRef2(String projectRef) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ProjectEndorsement> findByStatusCode4(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectEndorsement> findByRemarks(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectEndorsement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ProjectEndorsement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectEndorsement> findByStatusCode5(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ProjectEndorsement> findByProjectRef3(String projectRef) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectEndorsement> findByEndorsementNo4(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ProjectEndorsement> findByEndorsementNo5(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ProjectEndorsement> findByRemarks2(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectEndorsement> findByCargoClass(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectEndorsement> findByProjectRef4(String projectRef) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectEndorsement> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectEndorsement> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectEndorsement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectEndorsement> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectEndorsement> findByQuantity2(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectEndorsement> findByStatusCode6(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectEndorsement> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectEndorsement> findByQuantity3(int quantity) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectEndorsement> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectEndorsement> findByStatusCode7(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
