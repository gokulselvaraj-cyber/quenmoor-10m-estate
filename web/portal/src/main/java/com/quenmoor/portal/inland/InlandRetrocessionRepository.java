/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 1994-08-25.
 */
package com.quenmoor.portal.inland;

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
 * Component that archives inland retrocession after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2018-10-24
 */
@Repository
public class InlandRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandRetrocession> MAPPER = (rs, row) -> {
        InlandRetrocession entity = new InlandRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public InlandRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandRetrocession> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRetrocession> findByContactEmail(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandRetrocession> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<InlandRetrocession> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRetrocession> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandRetrocession> findByVesselName(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandRetrocession> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<InlandRetrocession> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRetrocession> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandRetrocession> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRetrocession> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRetrocession> findByVesselName2(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandRetrocession> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandRetrocession> findByVesselName3(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandRetrocession> findByVesselName4(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandRetrocession> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRetrocession> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, INLAND_REF, SETTLEMENT_DATE, PORT_OF_DISCHARGE, CONTACT_EMAIL FROM QNM.INLAND_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
