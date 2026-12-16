/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineDocumentRepository - generated from the policy administration domain model; maintained by hand since 2009-01-21.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts marine document when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2011-11-17
 */
@Repository
public class MarineDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineDocument> MAPPER = (rs, row) -> {
        MarineDocument entity = new MarineDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public MarineDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineDocument> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineDocument> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineDocument> findByCountryCode(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineDocument> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<MarineDocument> findByContainerCount(int containerCount) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineDocument> findByContainerCount2(int containerCount) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineDocument> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineDocument> findByContainerCount3(int containerCount) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineDocument> findByMarineRef(String marineRef) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDocument> findByRemarks(String remarks) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineDocument> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineDocument> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineDocument> findByMarineRef2(String marineRef) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDocument> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, MARINE_REF, CONTACT_EMAIL, GROSS_WEIGHT_KG, CARGO_CLASS FROM QNM.MARINE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
