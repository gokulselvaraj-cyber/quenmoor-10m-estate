/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageJournalRepository - generated from the policy administration domain model; maintained by hand since 2019-09-06.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves storage journal ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1996-08-18
 */
@Repository
public class StorageJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageJournal> MAPPER = (rs, row) -> {
        StorageJournal entity = new StorageJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public StorageJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageJournal> findByInsuredName(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByCargoClass(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageJournal> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findByCargoClass2(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageJournal> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageJournal> findByInsuredName2(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByStorageRef(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageJournal> findByInsuredName3(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByStorageRef2(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByStatusCode(String statusCode) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByInsuredName4(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByCargoClass3(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageJournal> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageJournal> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageJournal> findByInsuredName5(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByStorageRef3(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageJournal> findByJournalNo4(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByStorageRef4(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageJournal> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByRemarks(String remarks) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageJournal> findByRemarks2(String remarks) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageJournal> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageJournal> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageJournal> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageJournal> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByInsuredName6(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByStorageRef5(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByJournalNo5(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageJournal> findByStorageRef6(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByCargoClass4(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageJournal> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findByStatusCode2(String statusCode) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageJournal> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageJournal> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageJournal> findByJournalNo6(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageJournal> findByInsuredName7(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByStorageRef7(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByStorageRef8(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageJournal> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageJournal> findByCargoClass5(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageJournal> findByCargoClass6(String cargoClass) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageJournal> findByJournalNo7(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageJournal> findByStatusCode3(String statusCode) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageJournal> findByJournalNo8(String journalNo) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<StorageJournal> findByInsuredName8(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByInsuredName9(String insuredName) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageJournal> findByGrossAmount9(BigDecimal grossAmount) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageJournal> findByStorageRef9(String storageRef) {
        String sql = "SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM QNM.STORAGE_JOURNAL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

}
