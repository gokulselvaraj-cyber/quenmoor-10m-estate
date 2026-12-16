/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineInspectionRepository - generated from the policy administration domain model; maintained by hand since 2004-03-12.
 */
package com.quenmoor.portal.marine;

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
 * Component that posts marine inspection for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2001-03-05
 */
@Repository
public class MarineInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineInspection> MAPPER = (rs, row) -> {
        MarineInspection entity = new MarineInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public MarineInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineInspection> findByMarineRef(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInspection> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInspection> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByMarineRef2(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInspection> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<MarineInspection> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineInspection> findByPriority(int priority) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInspection> findByLineCount(int lineCount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineInspection> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInspection> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByLineCount2(int lineCount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineInspection> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<MarineInspection> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineInspection> findByMarineRef3(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInspection> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInspection> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineInspection> findByLineCount3(int lineCount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineInspection> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByMarineRef4(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInspection> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineInspection> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineInspection> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineInspection> findByMarineRef5(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInspection> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineInspection> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByPriority2(int priority) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInspection> findByContactEmail4(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInspection> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineInspection> findByLineCount4(int lineCount) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineInspection> findByMarineRef6(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInspection> findByMarineRef7(String marineRef) {
        String sql = "SELECT INSPECTION_NO, MARINE_REF, LINE_COUNT, PRIORITY, CONTACT_EMAIL FROM QNM.MARINE_INSPECTION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

}
