/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectJournalRepository - generated from the policy administration domain model; maintained by hand since 1996-01-07.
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
 * Component that enriches project journal for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2022-10-13
 */
@Repository
public class ProjectJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectJournal> MAPPER = (rs, row) -> {
        ProjectJournal entity = new ProjectJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public ProjectJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectJournal> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectJournal> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectJournal> findByProjectRef(String projectRef) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectJournal> findByProjectRef2(String projectRef) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectJournal> findByContactEmail(String contactEmail) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<ProjectJournal> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectJournal> findByCargoClass(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectJournal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectJournal> findByCountryCode(String countryCode) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectJournal> findByProjectRef3(String projectRef) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectJournal> findByContactEmail2(String contactEmail) {
        String sql = "SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM QNM.PROJECT_JOURNAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
