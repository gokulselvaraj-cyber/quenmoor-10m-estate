/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitJournalRepository - generated from the policy administration domain model; maintained by hand since 2009-10-17.
 */
package com.quenmoor.portal.transit;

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
 * Component that loads transit journal after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2007-09-10
 */
@Repository
public class TransitJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitJournal> MAPPER = (rs, row) -> {
        TransitJournal entity = new TransitJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public TransitJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitJournal> findByRemarks(String remarks) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitJournal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitJournal> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitJournal> findByRemarks2(String remarks) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitJournal> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitJournal> findByTransitRef(String transitRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitJournal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitJournal> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitJournal> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitJournal> findByTransitRef2(String transitRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitJournal> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitJournal> findByTransitRef3(String transitRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitJournal> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitJournal> findByInsuredName(String insuredName) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitJournal> findByTransitRef4(String transitRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<TransitJournal> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<TransitJournal> findByRemarks3(String remarks) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitJournal> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitJournal> findByQuantity(int quantity) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitJournal> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitJournal> findByInsuredName2(String insuredName) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<TransitJournal> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitJournal> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitJournal> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitJournal> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitJournal> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitJournal> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitJournal> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitJournal> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitJournal> findByRemarks4(String remarks) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitJournal> findByTransitRef5(String transitRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitJournal> findByTransitRef6(String transitRef) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitJournal> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitJournal> findByQuantity2(int quantity) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitJournal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitJournal> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitJournal> findByJournalNo4(String journalNo) {
        String sql = "SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM QNM.TRANSIT_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

}
