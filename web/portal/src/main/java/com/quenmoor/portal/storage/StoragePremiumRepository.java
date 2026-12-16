/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePremiumRepository - generated from the policy administration domain model; maintained by hand since 2005-02-28.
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
 * Component that reverses storage premium once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2010-02-16
 */
@Repository
public class StoragePremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StoragePremium> MAPPER = (rs, row) -> {
        StoragePremium entity = new StoragePremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public StoragePremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StoragePremium> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StoragePremium> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePremium> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StoragePremium> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StoragePremium> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StoragePremium> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByStorageRef(String storageRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePremium> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StoragePremium> findByRemarks(String remarks) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePremium> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StoragePremium> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePremium> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByRemarks2(String remarks) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePremium> findByContainerCount(int containerCount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StoragePremium> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StoragePremium> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByRemarks3(String remarks) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePremium> findByContainerCount2(int containerCount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StoragePremium> findByStorageRef2(String storageRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePremium> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StoragePremium> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StoragePremium> findByQuantity(int quantity) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<StoragePremium> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePremium> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StoragePremium> findByQuantity2(int quantity) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePremium> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StoragePremium> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePremium> findByContainerCount3(int containerCount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StoragePremium> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StoragePremium> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePremium> findByContainerCount4(int containerCount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StoragePremium> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StoragePremium> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePremium> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StoragePremium> findByContainerCount5(int containerCount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StoragePremium> findByQuantity3(int quantity) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePremium> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM QNM.STORAGE_PREMIUM WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
