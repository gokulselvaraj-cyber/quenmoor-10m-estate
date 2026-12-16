/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageClaimRepository - generated from the policy administration domain model; maintained by hand since 2013-03-10.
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
 * Component that reverses storage claim for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2003-12-04
 */
@Repository
public class StorageClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageClaim> MAPPER = (rs, row) -> {
        StorageClaim entity = new StorageClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public StorageClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageClaim> findByStorageRef(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageClaim> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByInsuredName(String insuredName) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClaim> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByInsuredName2(String insuredName) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClaim> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findByStatusCode(String statusCode) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageClaim> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageClaim> findByClaimNo2(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageClaim> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageClaim> findByStorageRef2(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findByClaimNo3(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByStorageRef3(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageClaim> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findByStorageRef4(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findByStorageRef5(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageClaim> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByClaimNo4(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageClaim> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageClaim> findByClaimNo5(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByClaimNo6(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageClaim> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageClaim> findByInsuredName3(String insuredName) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClaim> findByStatusCode2(String statusCode) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageClaim> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageClaim> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageClaim> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageClaim> findByStorageRef6(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByStorageRef7(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageClaim> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageClaim> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageClaim> findByClaimNo7(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageClaim> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageClaim> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findByStatusCode3(String statusCode) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageClaim> findByStorageRef8(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClaim> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClaim> findByInsuredName4(String insuredName) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClaim> findByClaimNo8(String claimNo) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<StorageClaim> findByStorageRef9(String storageRef) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClaim> findByInsuredName5(String insuredName) {
        String sql = "SELECT CLAIM_NO, STORAGE_REF, TREATY_REF, NET_AMOUNT, SETTLEMENT_DATE FROM QNM.STORAGE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
