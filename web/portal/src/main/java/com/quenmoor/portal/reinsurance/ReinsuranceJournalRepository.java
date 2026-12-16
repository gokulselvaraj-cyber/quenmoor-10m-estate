/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceJournalRepository - generated from the policy administration domain model; maintained by hand since 2020-09-02.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads reinsurance journal for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2025-07-09
 */
@Repository
public class ReinsuranceJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceJournal> MAPPER = (rs, row) -> {
        ReinsuranceJournal entity = new ReinsuranceJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public ReinsuranceJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceJournal> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceJournal> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceJournal> findByInsuredName(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceJournal> findByTreatyRef(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceJournal> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceJournal> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByInsuredName2(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByInsuredName3(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceJournal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceJournal> findByContainerCount(int containerCount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceJournal> findByInsuredName4(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceJournal> findByInsuredName5(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<ReinsuranceJournal> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceJournal> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceJournal> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceJournal> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceJournal> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceJournal> findByContainerCount2(int containerCount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceJournal> findByInsuredName6(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<ReinsuranceJournal> findByInsuredName7(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceJournal> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceJournal> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceJournal> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceJournal> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceJournal> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceJournal> findByInsuredName8(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceJournal> findByInsuredName9(String insuredName) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceJournal> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM QNM.REINSURANCE_JOURNAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

}
