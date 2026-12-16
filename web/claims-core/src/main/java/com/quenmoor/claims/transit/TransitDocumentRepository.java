/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitDocumentRepository - generated from the policy administration domain model; maintained by hand since 2012-05-14.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates transit document before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-06-25
 */
@Repository
public class TransitDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitDocument> MAPPER = (rs, row) -> {
        TransitDocument entity = new TransitDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public TransitDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitDocument> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitDocument> findByQuantity(int quantity) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDocument> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitDocument> findByLineCount(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitDocument> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitDocument> findByVesselName(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitDocument> findByLineCount2(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitDocument> findByTransitRef(String transitRef) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDocument> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitDocument> findByPerilCode(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitDocument> findByPerilCode2(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitDocument> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitDocument> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<TransitDocument> findByPerilCode3(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitDocument> findByQuantity2(int quantity) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDocument> findByQuantity3(int quantity) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDocument> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitDocument> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitDocument> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitDocument> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDocument> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDocument> findByLineCount3(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitDocument> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitDocument> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitDocument> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDocument> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDocument> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitDocument> findByQuantity4(int quantity) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDocument> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitDocument> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitDocument> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitDocument> findByVesselName2(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitDocument> findByVesselName3(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitDocument> findByPerilCode4(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<TransitDocument> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDocument> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitDocument> findByLineCount4(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitDocument> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitDocument> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDocument> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitDocument> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, TRANSIT_REF, APPROVED_FLAG, PERIL_CODE, CANCELLED_FLAG FROM QNM.TRANSIT_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
