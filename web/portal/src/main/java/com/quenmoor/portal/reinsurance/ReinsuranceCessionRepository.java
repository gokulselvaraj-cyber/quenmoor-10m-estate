/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCessionRepository - generated from the policy administration domain model; maintained by hand since 2004-04-21.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that extracts reinsurance cession when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2015-09-15
 */
@Repository
public class ReinsuranceCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceCession> MAPPER = (rs, row) -> {
        ReinsuranceCession entity = new ReinsuranceCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public ReinsuranceCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceCession> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCession> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCession> findByCountryCode(String countryCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceCession> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCession> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceCession> findByStatusCode(String statusCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCession> findByLineCount(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCession> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCession> findByStatusCode2(String statusCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCession> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCession> findByLineCount2(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCession> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByStatusCode3(String statusCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCession> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCession> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<ReinsuranceCession> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceCession> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCession> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCession> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<ReinsuranceCession> findByContactEmail(String contactEmail) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<ReinsuranceCession> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<ReinsuranceCession> findByLineCount3(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByCessionNo5(String cessionNo) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<ReinsuranceCession> findByStatusCode4(String statusCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCession> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceCession> findByLineCount4(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByStatusCode5(String statusCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCession> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCession> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCession> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCession> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByStatusCode6(String statusCode) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCession> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCession> findByLineCount5(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCession> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCession> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCession> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCession> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCession> findByLineCount6(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByLineCount7(int lineCount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCession> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCession> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCession> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCession> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceCession> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCession> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceCession> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCession> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCession> findByCessionNo6(String cessionNo) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<ReinsuranceCession> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCession> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CESSION_NO, REINSURANCE_REF, COUNTRY_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM QNM.REINSURANCE_CESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
