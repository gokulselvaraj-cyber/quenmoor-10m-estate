/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageDocumentRepository - generated from the policy administration domain model; maintained by hand since 2015-06-17.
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
 * Component that enriches storage document when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2007-10-14
 */
@Repository
public class StorageDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageDocument> MAPPER = (rs, row) -> {
        StorageDocument entity = new StorageDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public StorageDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageDocument> findByStatusCode(String statusCode) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageDocument> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageDocument> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageDocument> findByStatusCode2(String statusCode) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageDocument> findByStatusCode3(String statusCode) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<StorageDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<StorageDocument> findByRemarks(String remarks) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageDocument> findByQuantity(int quantity) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageDocument> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageDocument> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageDocument> findByRemarks2(String remarks) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageDocument> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageDocument> findByStatusCode4(String statusCode) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageDocument> findByStatusCode5(String statusCode) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageDocument> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageDocument> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageDocument> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageDocument> findByVesselName(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageDocument> findByRemarks3(String remarks) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageDocument> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageDocument> findByVesselName2(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, STORAGE_REF, PORT_OF_LOADING, STATUS_CODE, PORT_OF_DISCHARGE FROM QNM.STORAGE_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
