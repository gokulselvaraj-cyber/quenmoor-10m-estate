/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitWarrantyRepository - generated from the policy administration domain model; maintained by hand since 1998-01-06.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads transit warranty for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2017-09-21
 */
@Repository
public class TransitWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitWarranty> MAPPER = (rs, row) -> {
        TransitWarranty entity = new TransitWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public TransitWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitWarranty> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitWarranty> findByStatusCode(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitWarranty> findByLineCount(int lineCount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitWarranty> findByBrokerRef(String brokerRef) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<TransitWarranty> findByStatusCode2(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByStatusCode3(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByStatusCode4(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<TransitWarranty> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitWarranty> findByStatusCode5(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitWarranty> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitWarranty> findByStatusCode6(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitWarranty> findByLineCount2(int lineCount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitWarranty> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitWarranty> findByTransitRef(String transitRef) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitWarranty> findByQuantity(int quantity) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitWarranty> findByPerilCode(String perilCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitWarranty> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitWarranty> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitWarranty> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitWarranty> findByPerilCode2(String perilCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitWarranty> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitWarranty> findByPerilCode3(String perilCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitWarranty> findByPerilCode4(String perilCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitWarranty> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitWarranty> findByStatusCode7(String statusCode) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitWarranty> findByWarrantyNo3(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<TransitWarranty> findByQuantity2(int quantity) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitWarranty> findByLineCount3(int lineCount) {
        String sql = "SELECT WARRANTY_NO, TRANSIT_REF, TAX_AMOUNT, QUANTITY, PORT_OF_DISCHARGE FROM QNM.TRANSIT_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
