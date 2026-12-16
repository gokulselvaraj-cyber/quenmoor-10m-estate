/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreLimitRepository - generated from the policy administration domain model; maintained by hand since 2007-09-13.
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
 * Component that validates offshore limit once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2009-02-03
 */
@Repository
public class OffshoreLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreLimit> MAPPER = (rs, row) -> {
        OffshoreLimit entity = new OffshoreLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public OffshoreLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreLimit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreLimit> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLimit> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreLimit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreLimit> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLimit> findByPerilCode(String perilCode) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<OffshoreLimit> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<OffshoreLimit> findByPerilCode2(String perilCode) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreLimit> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreLimit> findByPerilCode3(String perilCode) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreLimit> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreLimit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreLimit> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreLimit> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreLimit> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<OffshoreLimit> findByLimitNo4(String limitNo) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<OffshoreLimit> findByContactEmail(String contactEmail) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreLimit> findByContactEmail2(String contactEmail) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreLimit> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreLimit> findByCountryCode(String countryCode) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreLimit> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM QNM.OFFSHORE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
