/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreJournalRepository - generated from the policy administration domain model; maintained by hand since 2020-12-27.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses offshore journal for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2015-04-05
 */
@Repository
public class OffshoreJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreJournal> MAPPER = (rs, row) -> {
        OffshoreJournal entity = new OffshoreJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public OffshoreJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreJournal> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreJournal> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreJournal> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreJournal> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<OffshoreJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<OffshoreJournal> findByQuantity(int quantity) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreJournal> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreJournal> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreJournal> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreJournal> findByContainerCount(int containerCount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreJournal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreJournal> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<OffshoreJournal> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshoreJournal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreJournal> findByContactEmail(String contactEmail) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreJournal> findByPriority(int priority) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreJournal> findByJournalNo4(String journalNo) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<OffshoreJournal> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreJournal> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreJournal> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreJournal> findByPriority2(int priority) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreJournal> findByPriority3(int priority) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreJournal> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreJournal> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshoreJournal> findByContainerCount2(int containerCount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreJournal> findByJournalNo5(String journalNo) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<OffshoreJournal> findByContactEmail2(String contactEmail) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreJournal> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreJournal> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreJournal> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM QNM.OFFSHORE_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
