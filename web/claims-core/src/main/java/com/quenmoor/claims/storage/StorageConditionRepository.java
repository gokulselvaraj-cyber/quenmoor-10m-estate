/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageConditionRepository - generated from the policy administration domain model; maintained by hand since 2022-06-15.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles storage condition for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2003-10-27
 */
@Repository
public class StorageConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageCondition> MAPPER = (rs, row) -> {
        StorageCondition entity = new StorageCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public StorageConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageCondition> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageCondition> findByPerilCode(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByPerilCode2(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageCondition> findByCargoClass(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByPerilCode3(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageCondition> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByPerilCode4(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByPerilCode5(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByQuantity(int quantity) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCondition> findByStorageRef(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCondition> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCondition> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByPerilCode6(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<StorageCondition> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByPerilCode7(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByStorageRef2(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCondition> findByCargoClass7(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCondition> findByQuantity2(int quantity) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCondition> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCondition> findByVesselName(String vesselName) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCondition> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCondition> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<StorageCondition> findByVesselName2(String vesselName) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCondition> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<StorageCondition> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByStorageRef3(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCondition> findByPerilCode8(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageCondition> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCondition> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageCondition> findByQuantity3(int quantity) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCondition> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageCondition> findByStorageRef4(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCondition> findByConditionNo4(String conditionNo) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<StorageCondition> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageCondition> findByCargoClass8(String cargoClass) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageCondition> findByStorageRef5(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCondition> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCondition> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCondition> findByStorageRef6(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCondition> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageCondition> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageCondition> findByPerilCode9(String perilCode) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCondition> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCondition> findByStorageRef7(String storageRef) {
        String sql = "SELECT CONDITION_NO, STORAGE_REF, LIEN_FLAG, EXPIRY_DATE, VOYAGE_REF FROM QNM.STORAGE_CONDITION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

}
