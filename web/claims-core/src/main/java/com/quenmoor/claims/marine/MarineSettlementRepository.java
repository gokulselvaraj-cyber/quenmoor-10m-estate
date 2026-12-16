/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineSettlementRepository - generated from the policy administration domain model; maintained by hand since 1999-02-09.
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
 * Component that recalculates marine settlement for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1999-08-20
 */
@Repository
public class MarineSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineSettlement> MAPPER = (rs, row) -> {
        MarineSettlement entity = new MarineSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public MarineSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineSettlement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineSettlement> findByLineCount(int lineCount) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSettlement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSettlement> findByLineCount2(int lineCount) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSettlement> findByCargoClass(String cargoClass) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineSettlement> findByPerilCode(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineSettlement> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<MarineSettlement> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineSettlement> findByCreatedBy(String createdBy) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSettlement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineSettlement> findByLineCount3(int lineCount) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSettlement> findByContactEmail(String contactEmail) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineSettlement> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineSettlement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineSettlement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineSettlement> findByPerilCode2(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineSettlement> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineSettlement> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineSettlement> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSettlement> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, EXPIRY_DATE, CONTACT_EMAIL FROM QNM.MARINE_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
