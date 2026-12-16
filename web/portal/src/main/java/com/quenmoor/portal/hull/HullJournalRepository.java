/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullJournalRepository - generated from the policy administration domain model; maintained by hand since 2003-04-18.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags hull journal ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2025-01-08
 */
@Repository
public class HullJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullJournal> MAPPER = (rs, row) -> {
        HullJournal entity = new HullJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public HullJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullJournal> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByInsuredName(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<HullJournal> findByInsuredName2(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByInsuredName3(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<HullJournal> findByCreatedBy(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByInsuredName4(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByTreatyRef(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByBrokerRef(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByInsuredName5(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByCargoClass(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullJournal> findByCreatedBy2(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByHullRef(String hullRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullJournal> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByCreatedBy3(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByCreatedBy4(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByHullRef2(String hullRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullJournal> findByCreatedBy5(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByCreatedBy6(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<HullJournal> findByInsuredName6(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByInsuredName7(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByCreatedBy7(String createdBy) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullJournal> findByInsuredName8(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullJournal> findByInsuredName9(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByInsuredName10(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullJournal> findByCargoClass2(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullJournal> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByHullRef3(String hullRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullJournal> findByTreatyRef10(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullJournal> findByCargoClass3(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullJournal> findByInsuredName11(String insuredName) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullJournal> findByHullRef4(String hullRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullJournal> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByCargoClass4(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullJournal> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullJournal> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullJournal> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findByCargoClass5(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullJournal> findByTreatyRef11(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullJournal> findByBrokerRef9(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullJournal> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.HULL_JOURNAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
