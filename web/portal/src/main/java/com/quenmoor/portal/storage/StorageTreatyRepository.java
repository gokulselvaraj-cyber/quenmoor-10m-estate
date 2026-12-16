/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageTreatyRepository - generated from the policy administration domain model; maintained by hand since 2018-01-07.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches storage treaty for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2002-04-10
 */
@Repository
public class StorageTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageTreaty> MAPPER = (rs, row) -> {
        StorageTreaty entity = new StorageTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public StorageTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageTreaty> findByInsuredName(String insuredName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageTreaty> findByPriority(int priority) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageTreaty> findByInsuredName2(String insuredName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageTreaty> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTreaty> findByInsuredName3(String insuredName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageTreaty> findByStorageRef(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByStorageRef2(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTreaty> findByStorageRef3(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageTreaty> findByInsuredName4(String insuredName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageTreaty> findByVesselName(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageTreaty> findByTreatyRef(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<StorageTreaty> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageTreaty> findByInsuredName5(String insuredName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageTreaty> findByPriority2(int priority) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageTreaty> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByStorageRef4(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageTreaty> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTreaty> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageTreaty> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByTreatyNo2(String treatyNo) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<StorageTreaty> findByTreatyNo3(String treatyNo) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<StorageTreaty> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByVesselName2(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageTreaty> findByVesselName3(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageTreaty> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByTreatyNo4(String treatyNo) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<StorageTreaty> findByVesselName4(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageTreaty> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTreaty> findByStorageRef5(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByVesselName5(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageTreaty> findByPriority3(int priority) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageTreaty> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageTreaty> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageTreaty> findByTreatyNo5(String treatyNo) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<StorageTreaty> findByTreatyNo6(String treatyNo) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<StorageTreaty> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTreaty> findByStorageRef6(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByVesselName6(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageTreaty> findByPriority4(int priority) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageTreaty> findByStorageRef7(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByStorageRef8(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByStorageRef9(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageTreaty> findByStorageRef10(String storageRef) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTreaty> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByUpdatedTs11(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByUpdatedTs12(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageTreaty> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTreaty> findByVesselName7(String vesselName) {
        String sql = "SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM QNM.STORAGE_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
