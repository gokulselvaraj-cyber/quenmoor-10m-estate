/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAuditRepository - generated from the policy administration domain model; maintained by hand since 2017-10-07.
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
 * Component that archives liability audit once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2015-01-08
 */
@Repository
public class LiabilityAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityAudit> MAPPER = (rs, row) -> {
        LiabilityAudit entity = new LiabilityAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public LiabilityAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityAudit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByAuditNo2(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByCountryCode(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByContactEmail(String contactEmail) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAudit> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityAudit> findByContactEmail2(String contactEmail) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAudit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityAudit> findByCountryCode2(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByContactEmail3(String contactEmail) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAudit> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityAudit> findByAuditNo3(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityAudit> findByContactEmail4(String contactEmail) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAudit> findByContactEmail5(String contactEmail) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAudit> findByCargoClass(String cargoClass) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAudit> findByCargoClass2(String cargoClass) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAudit> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByContactEmail6(String contactEmail) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAudit> findByAuditNo4(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByAuditNo5(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByAuditNo6(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByAuditNo7(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByLiabilityRef8(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByCountryCode3(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByCountryCode4(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByAuditNo8(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByCountryCode5(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByLiabilityRef9(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByCountryCode6(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByLiabilityRef10(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByAuditNo9(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityAudit> findByCountryCode7(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByCargoClass3(String cargoClass) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAudit> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByCargoClass4(String cargoClass) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAudit> findByLiabilityRef11(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByAuditNo10(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByLiabilityRef12(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByCountryCode8(String countryCode) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityAudit> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByCargoClass5(String cargoClass) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAudit> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityAudit> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findByLiabilityRef13(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAudit> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityAudit> findByAuditNo11(String auditNo) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<LiabilityAudit> findByReserveAmount8(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityAudit> findByCargoClass6(String cargoClass) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAudit> findByLiabilityRef14(String liabilityRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAudit> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM QNM.LIABILITY_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
