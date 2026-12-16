/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineEndorsementRepository - generated from the policy administration domain model; maintained by hand since 1999-02-19.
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
 * Component that posts marine endorsement when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2014-08-01
 */
@Repository
public class MarineEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineEndorsement> MAPPER = (rs, row) -> {
        MarineEndorsement entity = new MarineEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public MarineEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineEndorsement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineEndorsement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineEndorsement> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineEndorsement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineEndorsement> findByMarineRef(String marineRef) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineEndorsement> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineEndorsement> findByLineCount(int lineCount) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineEndorsement> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineEndorsement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineEndorsement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<MarineEndorsement> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineEndorsement> findByLineCount2(int lineCount) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineEndorsement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM QNM.MARINE_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
