/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2023-06-09.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates storage invoice when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2005-08-03
 */
@Repository
public class StorageInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageInvoice> MAPPER = (rs, row) -> {
        StorageInvoice entity = new StorageInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public StorageInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageInvoice> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageInvoice> findByRemarks(String remarks) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInvoice> findByStorageRef(String storageRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageInvoice> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageInvoice> findByLineCount(int lineCount) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageInvoice> findByLineCount2(int lineCount) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageInvoice> findByInsuredName(String insuredName) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageInvoice> findByInsuredName2(String insuredName) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageInvoice> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageInvoice> findByLineCount3(int lineCount) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageInvoice> findByLineCount4(int lineCount) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageInvoice> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageInvoice> findByInsuredName3(String insuredName) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageInvoice> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageInvoice> findByStorageRef2(String storageRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageInvoice> findByCreatedBy(String createdBy) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByStorageRef3(String storageRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageInvoice> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageInvoice> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageInvoice> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageInvoice> findByCreatedBy4(String createdBy) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageInvoice> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageInvoice> findByLineCount5(int lineCount) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageInvoice> findByStorageRef4(String storageRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageInvoice> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByInvoiceNo5(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByInvoiceNo6(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByStorageRef5(String storageRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageInvoice> findByRemarks2(String remarks) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInvoice> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageInvoice> findByInvoiceNo7(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findByCreatedBy5(String createdBy) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageInvoice> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageInvoice> findByInvoiceNo8(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<StorageInvoice> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM QNM.STORAGE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
