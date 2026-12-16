/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePremiumRepository - generated from the policy administration domain model; maintained by hand since 2013-02-01.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives marine premium so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2006-12-02
 */
@Repository
public class MarinePremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarinePremium> MAPPER = (rs, row) -> {
        MarinePremium entity = new MarinePremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public MarinePremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarinePremium> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePremium> findByStatusCode(String statusCode) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarinePremium> findByRemarks(String remarks) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarinePremium> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarinePremium> findByRemarks2(String remarks) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarinePremium> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePremium> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarinePremium> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarinePremium> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarinePremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<MarinePremium> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePremium> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePremium> findByCreatedBy(String createdBy) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarinePremium> findByStatusCode2(String statusCode) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarinePremium> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePremium> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarinePremium> findByStatusCode3(String statusCode) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarinePremium> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePremium> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarinePremium> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarinePremium> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePremium> findByMarineRef(String marineRef) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePremium> findByVesselName(String vesselName) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePremium> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePremium> findByStatusCode4(String statusCode) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarinePremium> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarinePremium> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePremium> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePremium> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarinePremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<MarinePremium> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarinePremium> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarinePremium> findByMarineRef2(String marineRef) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePremium> findByVesselName2(String vesselName) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePremium> findByStatusCode5(String statusCode) {
        String sql = "SELECT PREMIUM_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_AMOUNT, LIEN_FLAG FROM QNM.MARINE_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
