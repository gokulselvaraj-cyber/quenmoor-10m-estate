/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageExcessRepository - generated from the policy administration domain model; maintained by hand since 2003-04-19.
 */
package com.quenmoor.claims.storage;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags storage excess once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1996-01-28
 */
@Repository
public class StorageExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageExcess> MAPPER = (rs, row) -> {
        StorageExcess entity = new StorageExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public StorageExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageExcess> findByStorageRef(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExcess> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByCreatedBy(String createdBy) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByCreatedBy2(String createdBy) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageExcess> findByCreatedBy3(String createdBy) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageExcess> findByStorageRef2(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExcess> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageExcess> findByCreatedBy4(String createdBy) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageExcess> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByStorageRef3(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExcess> findByCreatedBy5(String createdBy) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageExcess> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageExcess> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageExcess> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByStorageRef4(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExcess> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageExcess> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByStorageRef5(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExcess> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByLineCount(int lineCount) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByInsuredName5(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageExcess> findByInsuredName6(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByLineCount2(int lineCount) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageExcess> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByStorageRef6(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExcess> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageExcess> findByExcessNo5(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageExcess> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageExcess> findByInsuredName7(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByExcessNo6(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByInsuredName8(String insuredName) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageExcess> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageExcess> findByExcessNo7(String excessNo) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<StorageExcess> findByStorageRef7(String storageRef) {
        String sql = "SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.STORAGE_EXCESS WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

}
