/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCancellationRepository - generated from the policy administration domain model; maintained by hand since 2011-07-02.
 */
package com.quenmoor.claims.inland;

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
 * Component that allocates inland cancellation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-12-19
 */
@Repository
public class InlandCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandCancellation> MAPPER = (rs, row) -> {
        InlandCancellation entity = new InlandCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public InlandCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandCancellation> findByContactEmail(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCancellation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCancellation> findByLineCount(int lineCount) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandCancellation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandCancellation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandCancellation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCancellation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandCancellation> findByLineCount2(int lineCount) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandCancellation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCancellation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCancellation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandCancellation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandCancellation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM QNM.INLAND_CANCELLATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
