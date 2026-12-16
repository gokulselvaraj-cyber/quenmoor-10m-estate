/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectWarrantyRepository - generated from the policy administration domain model; maintained by hand since 1998-10-22.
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
 * Component that archives project warranty for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-12-21
 */
@Repository
public class ProjectWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectWarranty> MAPPER = (rs, row) -> {
        ProjectWarranty entity = new ProjectWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public ProjectWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectWarranty> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectWarranty> findByCreatedBy(String createdBy) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectWarranty> findByPriority(int priority) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectWarranty> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectWarranty> findByQuantity(int quantity) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectWarranty> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectWarranty> findByLineCount(int lineCount) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectWarranty> findByLineCount2(int lineCount) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectWarranty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectWarranty> findByProjectRef(String projectRef) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectWarranty> findByContactEmail(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectWarranty> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectWarranty> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectWarranty> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectWarranty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, PROJECT_REF, CANCELLED_FLAG, CREATED_BY, PRIORITY FROM QNM.PROJECT_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
