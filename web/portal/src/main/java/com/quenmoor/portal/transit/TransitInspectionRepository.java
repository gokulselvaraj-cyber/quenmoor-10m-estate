/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInspectionRepository - generated from the policy administration domain model; maintained by hand since 2014-02-20.
 */
package com.quenmoor.portal.transit;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates transit inspection ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2003-03-03
 */
@Repository
public class TransitInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitInspection> MAPPER = (rs, row) -> {
        TransitInspection entity = new TransitInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public TransitInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitInspection> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInspection> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitInspection> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInspection> findByTransitRef(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInspection> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitInspection> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitInspection> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInspection> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitInspection> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInspection> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitInspection> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitInspection> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitInspection> findByTransitRef2(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInspection> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitInspection> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitInspection> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<TransitInspection> findByLineCount(int lineCount) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<TransitInspection> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitInspection> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitInspection> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitInspection> findByTransitRef3(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<TransitInspection> findByLineCount2(int lineCount) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInspection> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInspection> findByTransitRef4(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInspection> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitInspection> findByInspectionNo4(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<TransitInspection> findByTransitRef5(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInspection> findByContactEmail4(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitInspection> findByLineCount3(int lineCount) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInspection> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitInspection> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInspection> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitInspection> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitInspection> findByTransitRef6(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInspection> findByTransitRef7(String transitRef) {
        String sql = "SELECT INSPECTION_NO, TRANSIT_REF, BROKER_REF, CREATED_TS, LINE_COUNT FROM QNM.TRANSIT_INSPECTION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

}
