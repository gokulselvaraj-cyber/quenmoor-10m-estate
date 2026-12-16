/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityJournalRepository - generated from the policy administration domain model; maintained by hand since 2009-10-06.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on liability journal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2009-12-10
 */
@Repository
public class LiabilityJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityJournal> MAPPER = (rs, row) -> {
        LiabilityJournal entity = new LiabilityJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public LiabilityJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityJournal> findByVesselName(String vesselName) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityJournal> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityJournal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityJournal> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityJournal> findByVoyageRef(String voyageRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityJournal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityJournal> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityJournal> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<LiabilityJournal> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityJournal> findByTreatyRef(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityJournal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityJournal> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<LiabilityJournal> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<LiabilityJournal> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityJournal> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityJournal> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityJournal> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityJournal> findByJournalNo4(String journalNo) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<LiabilityJournal> findByContactEmail(String contactEmail) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityJournal> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityJournal> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityJournal> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityJournal> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityJournal> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityJournal> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityJournal> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityJournal> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityJournal> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityJournal> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityJournal> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityJournal> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityJournal> findByVesselName2(String vesselName) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityJournal> findByVesselName3(String vesselName) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityJournal> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityJournal> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityJournal> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM QNM.LIABILITY_JOURNAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
