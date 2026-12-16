/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoExposureRepository - generated from the policy administration domain model; maintained by hand since 2015-01-14.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses cargo exposure so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2003-01-05
 */
@Repository
public class CargoExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoExposure> MAPPER = (rs, row) -> {
        CargoExposure entity = new CargoExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public CargoExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoExposure> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findByCargoRef(String cargoRef) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoExposure> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExposure> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoExposure> findByRemarks(String remarks) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoExposure> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoExposure> findByCargoRef2(String cargoRef) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<CargoExposure> findByRemarks2(String remarks) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoExposure> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findByCargoRef3(String cargoRef) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoExposure> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExposure> findByExposureNo2(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<CargoExposure> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExposure> findByExposureNo3(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<CargoExposure> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExposure> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findByExposureNo4(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<CargoExposure> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoExposure> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExposure> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findByPerilCode3(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExposure> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExposure> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExposure> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findByPerilCode4(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExposure> findByExposureNo5(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<CargoExposure> findByRemarks3(String remarks) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoExposure> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExposure> findByPerilCode5(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExposure> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoExposure> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExposure> findByRemarks4(String remarks) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoExposure> findByPerilCode6(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExposure> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExposure> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoExposure> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExposure> findByContactEmail3(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM QNM.CARGO_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
