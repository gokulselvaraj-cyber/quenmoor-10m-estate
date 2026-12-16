/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreQuoteRepository - generated from the policy administration domain model; maintained by hand since 2012-10-10.
 */
package com.quenmoor.portal.offshore;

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
 * Component that posts offshore quote when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2011-06-01
 */
@Repository
public class OffshoreQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreQuote> MAPPER = (rs, row) -> {
        OffshoreQuote entity = new OffshoreQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public OffshoreQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreQuote> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreQuote> findByVesselName(String vesselName) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreQuote> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<OffshoreQuote> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreQuote> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreQuote> findByVesselName2(String vesselName) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreQuote> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreQuote> findByInsuredName(String insuredName) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreQuote> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreQuote> findByVesselName3(String vesselName) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreQuote> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreQuote> findByVesselName4(String vesselName) {
        String sql = "SELECT QUOTE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, VESSEL_NAME, INSURED_NAME FROM QNM.OFFSHORE_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
