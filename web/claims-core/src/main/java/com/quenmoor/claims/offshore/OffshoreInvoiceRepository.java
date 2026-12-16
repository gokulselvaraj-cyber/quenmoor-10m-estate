/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2012-05-04.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens offshore invoice before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-05-15
 */
@Repository
public class OffshoreInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreInvoice> MAPPER = (rs, row) -> {
        OffshoreInvoice entity = new OffshoreInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public OffshoreInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreInvoice> findByContainerCount(int containerCount) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreInvoice> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreInvoice> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreInvoice> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreInvoice> findByVesselName(String vesselName) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreInvoice> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<OffshoreInvoice> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreInvoice> findByVesselName2(String vesselName) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreInvoice> findByPriority(int priority) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<OffshoreInvoice> findByVesselName3(String vesselName) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<OffshoreInvoice> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreInvoice> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreInvoice> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreInvoice> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<OffshoreInvoice> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreInvoice> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT INVOICE_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_INVOICE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
