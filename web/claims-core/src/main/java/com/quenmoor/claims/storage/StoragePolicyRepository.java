/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePolicyRepository - generated from the policy administration domain model; maintained by hand since 2025-09-11.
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
 * Component that reverses storage policy for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2004-06-10
 */
@Repository
public class StoragePolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StoragePolicy> MAPPER = (rs, row) -> {
        StoragePolicy entity = new StoragePolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public StoragePolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StoragePolicy> findByStorageRef(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByInsuredName(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StoragePolicy> findByInsuredName2(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByVesselName(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByInsuredName3(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findByPolicyNo(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByStatusCode(String statusCode) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePolicy> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByPolicyNo2(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByStorageRef2(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StoragePolicy> findByPolicyNo3(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByPolicyNo4(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByStorageRef3(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StoragePolicy> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByStorageRef4(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findByVesselName2(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StoragePolicy> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByInsuredName4(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findByVesselName3(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByStorageRef5(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByStorageRef6(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByInsuredName5(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByContactEmail(String contactEmail) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePolicy> findByVesselName4(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByContactEmail2(String contactEmail) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePolicy> findByStatusCode2(String statusCode) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePolicy> findByPolicyNo5(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByInsuredName6(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findByVesselName5(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByPolicyNo6(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByVesselName6(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByVesselName7(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByPolicyNo7(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByInsuredName7(String insuredName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePolicy> findByStatusCode3(String statusCode) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePolicy> findByPolicyNo8(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByContactEmail3(String contactEmail) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePolicy> findByVesselName8(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findBySettlementDate10(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByVesselName9(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByVesselName10(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StoragePolicy> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByStatusCode4(String statusCode) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePolicy> findByPolicyNo9(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByStorageRef7(String storageRef) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePolicy> findByStatusCode5(String statusCode) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePolicy> findByPolicyNo10(String policyNo) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<StoragePolicy> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StoragePolicy> findBySettlementDate11(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePolicy> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StoragePolicy> findByVesselName11(String vesselName) {
        String sql = "SELECT POLICY_NO, STORAGE_REF, SETTLEMENT_DATE, VESSEL_NAME, STATUS_CODE FROM QNM.STORAGE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
