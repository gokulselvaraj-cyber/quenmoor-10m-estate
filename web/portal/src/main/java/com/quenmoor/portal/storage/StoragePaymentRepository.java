/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePaymentRepository - generated from the policy administration domain model; maintained by hand since 2025-01-02.
 */
package com.quenmoor.portal.storage;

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
 * Component that reports on storage payment so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2021-05-13
 */
@Repository
public class StoragePaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StoragePayment> MAPPER = (rs, row) -> {
        StoragePayment entity = new StoragePayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public StoragePaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StoragePayment> findByInsuredName(String insuredName) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePayment> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StoragePayment> findByCargoClass(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StoragePayment> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByStorageRef(String storageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePayment> findByInsuredName2(String insuredName) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePayment> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByStorageRef2(String storageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePayment> findByStorageRef3(String storageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePayment> findByContactEmail(String contactEmail) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePayment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StoragePayment> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePayment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StoragePayment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StoragePayment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StoragePayment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StoragePayment> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePayment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StoragePayment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StoragePayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<StoragePayment> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StoragePayment> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StoragePayment> findByStorageRef4(String storageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePayment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StoragePayment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StoragePayment> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StoragePayment> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StoragePayment> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<StoragePayment> findByInsuredName3(String insuredName) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePayment> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StoragePayment> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePayment> findByStorageRef5(String storageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePayment> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePayment> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePayment> findByStorageRef6(String storageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePayment> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StoragePayment> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PAYMENT_NO, STORAGE_REF, VOYAGE_REF, CREATED_TS, INSURED_NAME FROM QNM.STORAGE_PAYMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
