/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageManifestRepository - generated from the policy administration domain model; maintained by hand since 2017-08-12.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads storage manifest when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2024-01-13
 */
@Repository
public class StorageManifestRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageManifest> MAPPER = (rs, row) -> {
        StorageManifest entity = new StorageManifest();
        entity.setManifestNo(rs.getString("MANIFEST_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public StorageManifestRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageManifest> findByQuantity(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findByRemarks(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByManifestNo(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<StorageManifest> findByCreatedBy(String createdBy) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageManifest> findByQuantity2(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findByRemarks2(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByStorageRef(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageManifest> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageManifest> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageManifest> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageManifest> findByQuantity3(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findByCreatedBy2(String createdBy) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageManifest> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageManifest> findByStorageRef2(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageManifest> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageManifest> findByRemarks3(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByRemarks4(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByRemarks5(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByRemarks6(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByStorageRef3(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageManifest> findByRemarks7(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByStorageRef4(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByCargoClass(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageManifest> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageManifest> findByQuantity4(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageManifest> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageManifest> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageManifest> findByStorageRef5(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByStorageRef6(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageManifest> findByCountryCode(String countryCode) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageManifest> findByCargoClass2(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageManifest> findByQuantity5(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageManifest> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageManifest> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageManifest> findByQuantity6(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageManifest> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageManifest> findByRemarks8(String remarks) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageManifest> findByManifestNo2(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<StorageManifest> findByCargoClass3(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageManifest> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageManifest> findByManifestNo3(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<StorageManifest> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageManifest> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageManifest> findByQuantity7(int quantity) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageManifest> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageManifest> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageManifest> findByCountryCode2(String countryCode) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageManifest> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageManifest> findByStorageRef7(String storageRef) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageManifest> findByCargoClass4(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageManifest> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageManifest> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, STORAGE_REF, CARGO_CLASS, SURVEYOR_REF, REMARKS FROM QNM.STORAGE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
