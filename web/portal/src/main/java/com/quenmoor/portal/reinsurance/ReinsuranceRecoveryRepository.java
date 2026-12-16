/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2024-08-25.
 */
package com.quenmoor.portal.reinsurance;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens reinsurance recovery for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-05-02
 */
@Repository
public class ReinsuranceRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceRecovery> MAPPER = (rs, row) -> {
        ReinsuranceRecovery entity = new ReinsuranceRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public ReinsuranceRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceRecovery> findByVesselName(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByVesselName2(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRecovery> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByInsuredName(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByPriority(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRecovery> findByRemarks(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByPriority2(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByVesselName3(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByRemarks2(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo3(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByVesselName4(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByLineCount(int lineCount) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceRecovery> findByLineCount2(int lineCount) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceRecovery> findByRemarks3(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByRemarks4(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo4(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByVesselName5(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByLineCount3(int lineCount) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceRecovery> findByVesselName6(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRecovery> findByVesselName7(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByPriority3(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo5(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo6(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByPriority4(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByLineCount4(int lineCount) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceRecovery> findByExpiryDate10(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByVesselName8(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByPriority5(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByRemarks5(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByInsuredName5(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByPriority6(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByVesselName9(String vesselName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRecovery> findByRemarks6(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRecovery> findByRecoveryNo7(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ReinsuranceRecovery> findByExpiryDate11(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByInsuredName6(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByExpiryDate12(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByPriority7(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRecovery> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRecovery> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRecovery> findByExpiryDate13(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRecovery> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRecovery> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRecovery> findByInsuredName7(String insuredName) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRecovery> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRecovery> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRecovery> findByPriority8(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByPriority9(int priority) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceRecovery> findByRemarks7(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRecovery> findByRemarks8(String remarks) {
        String sql = "SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM QNM.REINSURANCE_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
