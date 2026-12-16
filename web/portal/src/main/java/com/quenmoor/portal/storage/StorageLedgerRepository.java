/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLedgerRepository - generated from the policy administration domain model; maintained by hand since 2016-04-23.
 */
package com.quenmoor.portal.storage;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts storage ledger for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2006-11-14
 */
@Repository
public class StorageLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageLedger> MAPPER = (rs, row) -> {
        StorageLedger entity = new StorageLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public StorageLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageLedger> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageLedger> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageLedger> findByContainerCount(int containerCount) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageLedger> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageLedger> findByContainerCount2(int containerCount) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageLedger> findByContainerCount3(int containerCount) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageLedger> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageLedger> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLedger> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<StorageLedger> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageLedger> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageLedger> findByContainerCount4(int containerCount) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageLedger> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<StorageLedger> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLedger> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLedger> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.STORAGE_LEDGER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
