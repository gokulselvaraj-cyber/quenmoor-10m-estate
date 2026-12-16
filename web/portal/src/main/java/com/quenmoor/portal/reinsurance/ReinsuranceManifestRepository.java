/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceManifestRepository - generated from the policy administration domain model; maintained by hand since 2011-04-05.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives reinsurance manifest for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-05-03
 */
@Repository
public class ReinsuranceManifestRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceManifest> MAPPER = (rs, row) -> {
        ReinsuranceManifest entity = new ReinsuranceManifest();
        entity.setManifestNo(rs.getString("MANIFEST_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public ReinsuranceManifestRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceManifest> findByContactEmail(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByPriority(int priority) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceManifest> findByManifestNo(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ReinsuranceManifest> findByContactEmail2(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceManifest> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceManifest> findByContactEmail3(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByManifestNo2(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ReinsuranceManifest> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceManifest> findByPriority2(int priority) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceManifest> findByVesselName(String vesselName) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceManifest> findByPriority3(int priority) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceManifest> findByVesselName2(String vesselName) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceManifest> findByManifestNo3(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ReinsuranceManifest> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceManifest> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceManifest> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceManifest> findByContactEmail4(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceManifest> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceManifest> findByContactEmail5(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByVesselName3(String vesselName) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceManifest> findByContactEmail6(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceManifest> findByContactEmail7(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceManifest> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceManifest> findByVesselName4(String vesselName) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceManifest> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceManifest> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceManifest> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceManifest> findByManifestNo4(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ReinsuranceManifest> findByVesselName5(String vesselName) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceManifest> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceManifest> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceManifest> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceManifest> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceManifest> findByManifestNo5(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ReinsuranceManifest> findByContactEmail8(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceManifest> findByContactEmail9(String contactEmail) {
        String sql = "SELECT MANIFEST_NO, REINSURANCE_REF, CONTACT_EMAIL, PRIORITY, SUM_INSURED FROM QNM.REINSURANCE_MANIFEST WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
