/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRateRepository - generated from the policy administration domain model; maintained by hand since 2007-12-06.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on cargo rate for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2021-08-02
 */
@Repository
public class CargoRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoRate> MAPPER = (rs, row) -> {
        CargoRate entity = new CargoRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public CargoRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoRate> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRate> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRate> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRate> findByCountryCode(String countryCode) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<CargoRate> findByInsuredName(String insuredName) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRate> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRate> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRate> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRate> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRate> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<CargoRate> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRate> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoRate> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRate> findByInsuredName2(String insuredName) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<CargoRate> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRate> findByInsuredName3(String insuredName) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRate> findByCountryCode2(String countryCode) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoRate> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoRate> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRate> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRate> findByCountryCode3(String countryCode) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<CargoRate> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRate> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoRate> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM QNM.CARGO_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
