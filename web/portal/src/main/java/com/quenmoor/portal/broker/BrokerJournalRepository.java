/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerJournalRepository - generated from the policy administration domain model; maintained by hand since 2025-07-06.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens broker journal before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2019-07-15
 */
@Repository
public class BrokerJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerJournal> MAPPER = (rs, row) -> {
        BrokerJournal entity = new BrokerJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public BrokerJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerJournal> findByInsuredName(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerJournal> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerJournal> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerJournal> findByInsuredName2(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByInsuredName3(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByTreatyRef(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByBrokerRef(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerJournal> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerJournal> findByInsuredName4(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByInsuredName5(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerJournal> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerJournal> findByInsuredName6(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerJournal> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByContainerCount(int containerCount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerJournal> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerJournal> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByInsuredName7(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByContainerCount2(int containerCount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerJournal> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerJournal> findByContainerCount3(int containerCount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerJournal> findByInsuredName8(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerJournal> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerJournal> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerJournal> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerJournal> findByContainerCount4(int containerCount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerJournal> findByInsuredName9(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerJournal> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerJournal> findByJournalNo4(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByJournalNo5(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerJournal> findByContainerCount5(int containerCount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerJournal> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerJournal> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerJournal> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerJournal> findByJournalNo6(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByJournalNo7(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByInsuredName10(String insuredName) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerJournal> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerJournal> findByJournalNo8(String journalNo) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<BrokerJournal> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByContainerCount6(int containerCount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerJournal> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerJournal> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM QNM.BROKER_JOURNAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
