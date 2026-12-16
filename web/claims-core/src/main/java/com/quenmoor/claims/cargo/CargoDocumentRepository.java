/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoDocumentRepository - generated from the policy administration domain model; maintained by hand since 2009-11-28.
 */
package com.quenmoor.claims.cargo;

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
 * Component that loads cargo document for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2011-01-15
 */
@Repository
public class CargoDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoDocument> MAPPER = (rs, row) -> {
        CargoDocument entity = new CargoDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public CargoDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoDocument> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoDocument> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoDocument> findByVoyageRef(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoDocument> findByLineCount(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoDocument> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoDocument> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoDocument> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoDocument> findByInsuredName(String insuredName) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoDocument> findByContactEmail(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoDocument> findByCargoRef(String cargoRef) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoDocument> findByCreatedBy(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoDocument> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<CargoDocument> findByInsuredName2(String insuredName) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoDocument> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoDocument> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoDocument> findByContactEmail2(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoDocument> findByCreatedBy2(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, CARGO_REF, VOYAGE_REF, CREATED_BY, CURRENCY_CODE FROM QNM.CARGO_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
