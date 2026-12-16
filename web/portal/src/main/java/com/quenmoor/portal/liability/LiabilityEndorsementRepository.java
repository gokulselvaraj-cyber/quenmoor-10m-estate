/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2023-11-11.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches liability endorsement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2021-10-20
 */
@Repository
public class LiabilityEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityEndorsement> MAPPER = (rs, row) -> {
        LiabilityEndorsement entity = new LiabilityEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public LiabilityEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityEndorsement> findByCountryCode(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByInsuredName(String insuredName) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityEndorsement> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityEndorsement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityEndorsement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityEndorsement> findByCountryCode2(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityEndorsement> findByInsuredName2(String insuredName) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByRemarks(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityEndorsement> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityEndorsement> findByInsuredName3(String insuredName) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityEndorsement> findByStatusCode(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityEndorsement> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityEndorsement> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityEndorsement> findByCountryCode3(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityEndorsement> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityEndorsement> findByStatusCode2(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityEndorsement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByEndorsementNo4(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByEndorsementNo5(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByEndorsementNo6(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByStatusCode3(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityEndorsement> findByCreatedBy(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityEndorsement> findByCreatedBy3(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityEndorsement> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityEndorsement> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityEndorsement> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityEndorsement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityEndorsement> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityEndorsement> findByCountryCode4(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityEndorsement> findByCountryCode5(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityEndorsement> findByInsuredName4(String insuredName) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityEndorsement> findByStatusCode4(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityEndorsement> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityEndorsement> findByStatusCode5(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityEndorsement> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityEndorsement> findByEndorsementNo7(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<LiabilityEndorsement> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityEndorsement> findByRemarks2(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityEndorsement> findByInsuredName5(String insuredName) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityEndorsement> findByCountryCode6(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityEndorsement> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityEndorsement> findByCreatedBy4(String createdBy) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityEndorsement> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT ENDORSEMENT_NO, LIABILITY_REF, INSURED_NAME, REMARKS, CREATED_BY FROM QNM.LIABILITY_ENDORSEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
