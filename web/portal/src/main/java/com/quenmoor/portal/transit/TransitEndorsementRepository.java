/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitEndorsementRepository - generated from the policy administration domain model; maintained by hand since 1998-05-27.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches transit endorsement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-01-08
 */
@Repository
public class TransitEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitEndorsement> MAPPER = (rs, row) -> {
        TransitEndorsement entity = new TransitEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public TransitEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitEndorsement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitEndorsement> findByTransitRef(String transitRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitEndorsement> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitEndorsement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitEndorsement> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitEndorsement> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitEndorsement> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitEndorsement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitEndorsement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitEndorsement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitEndorsement> findByContactEmail(String contactEmail) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitEndorsement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitEndorsement> findByTransitRef2(String transitRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitEndorsement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitEndorsement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitEndorsement> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitEndorsement> findByStatusCode(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByEndorsementNo4(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByStatusCode2(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitEndorsement> findByTransitRef3(String transitRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitEndorsement> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitEndorsement> findByStatusCode3(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitEndorsement> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitEndorsement> findByEndorsementNo5(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByStatusCode4(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByEndorsementNo6(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitEndorsement> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitEndorsement> findByEndorsementNo7(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitEndorsement> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitEndorsement> findByEndorsementNo8(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByEndorsementNo9(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<TransitEndorsement> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByStatusCode5(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitEndorsement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitEndorsement> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitEndorsement> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitEndorsement> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitEndorsement> findByTaxAmount8(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitEndorsement> findByStatusCode6(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByStatusCode7(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitEndorsement> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitEndorsement> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByTransitRef4(String transitRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitEndorsement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitEndorsement> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitEndorsement> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitEndorsement> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitEndorsement> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, LIEN_FLAG FROM QNM.TRANSIT_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
