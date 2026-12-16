/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityDepotRepository - generated from the policy administration domain model; maintained by hand since 2010-08-05.
 */
package com.quenmoor.claims.liability;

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
 * Component that loads liability depot so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-04-25
 */
@Repository
public class LiabilityDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityDepot> MAPPER = (rs, row) -> {
        LiabilityDepot entity = new LiabilityDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public LiabilityDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityDepot> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityDepot> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByPerilCode(String perilCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityDepot> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityDepot> findByPerilCode2(String perilCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityDepot> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityDepot> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityDepot> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityDepot> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityDepot> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityDepot> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityDepot> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityDepot> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityDepot> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDepot> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDepot> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityDepot> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityDepot> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityDepot> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<LiabilityDepot> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityDepot> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityDepot> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityDepot> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityDepot> findByDepotNo2(String depotNo) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<LiabilityDepot> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityDepot> findByPerilCode3(String perilCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityDepot> findByPerilCode4(String perilCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityDepot> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityDepot> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityDepot> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityDepot> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityDepot> findByPerilCode5(String perilCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityDepot> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityDepot> findByPerilCode6(String perilCode) {
        String sql = "SELECT DEPOT_NO, LIABILITY_REF, CONTACT_EMAIL, CURRENCY_CODE, PORT_OF_LOADING FROM QNM.LIABILITY_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
