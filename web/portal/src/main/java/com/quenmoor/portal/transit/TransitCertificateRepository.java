/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCertificateRepository - generated from the policy administration domain model; maintained by hand since 1999-09-09.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves transit certificate for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2012-05-15
 */
@Repository
public class TransitCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitCertificate> MAPPER = (rs, row) -> {
        TransitCertificate entity = new TransitCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public TransitCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitCertificate> findByTransitRef(String transitRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCertificate> findByContactEmail(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCertificate> findByTransitRef2(String transitRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<TransitCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<TransitCertificate> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitCertificate> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitCertificate> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitCertificate> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitCertificate> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCertificate> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCertificate> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCertificate> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitCertificate> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitCertificate> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCertificate> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCertificate> findByStatusCode(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitCertificate> findByTransitRef3(String transitRef) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCertificate> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCertificate> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCertificate> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, TRANSIT_REF, STATUS_CODE, COUNTRY_CODE, SURVEYOR_REF FROM QNM.TRANSIT_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
