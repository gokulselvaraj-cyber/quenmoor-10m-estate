/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerDocumentRepository - generated from the policy administration domain model; maintained by hand since 2020-11-22.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens broker document before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2022-10-28
 */
@Repository
public class BrokerDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerDocument> MAPPER = (rs, row) -> {
        BrokerDocument entity = new BrokerDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public BrokerDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerDocument> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerDocument> findByTreatyRef(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDocument> findByPriority(int priority) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerDocument> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<BrokerDocument> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDocument> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDocument> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerDocument> findByPriority2(int priority) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerDocument> findByQuantity(int quantity) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerDocument> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDocument> findByPerilCode(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerDocument> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerDocument> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerDocument> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerDocument> findByPerilCode2(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerDocument> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDocument> findByQuantity2(int quantity) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerDocument> findByPriority3(int priority) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerDocument> findByQuantity3(int quantity) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerDocument> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDocument> findByQuantity4(int quantity) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerDocument> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDocument> findByCreatedBy(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerDocument> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDocument> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerDocument> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerDocument> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerDocument> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerDocument> findByPerilCode3(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerDocument> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM QNM.BROKER_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
