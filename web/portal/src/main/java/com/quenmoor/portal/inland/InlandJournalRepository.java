/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandJournalRepository - generated from the policy administration domain model; maintained by hand since 2011-09-20.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads inland journal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2025-06-03
 */
@Repository
public class InlandJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandJournal> MAPPER = (rs, row) -> {
        InlandJournal entity = new InlandJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public InlandJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<InlandJournal> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<InlandJournal> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandJournal> findByCreatedBy(String createdBy) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandJournal> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandJournal> findByLineCount(int lineCount) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandJournal> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandJournal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandJournal> findByCreatedBy2(String createdBy) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandJournal> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandJournal> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandJournal> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandJournal> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandJournal> findByCargoClass(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandJournal> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandJournal> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandJournal> findByLineCount2(int lineCount) {
        String sql = "SELECT JOURNAL_NO, INLAND_REF, EFFECTIVE_DATE, SURVEYOR_REF, CARGO_CLASS FROM QNM.INLAND_JOURNAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
