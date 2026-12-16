/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoSlipRepository - generated from the policy administration domain model; maintained by hand since 2022-04-17.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts cargo slip for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1997-11-06
 */
@Repository
public class CargoSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoSlip> MAPPER = (rs, row) -> {
        CargoSlip entity = new CargoSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public CargoSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoSlip> findByInsuredName(String insuredName) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoSlip> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoSlip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoSlip> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoSlip> findByCountryCode(String countryCode) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSlip> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSlip> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSlip> findByCountryCode2(String countryCode) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSlip> findByInsuredName2(String insuredName) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoSlip> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoSlip> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoSlip> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoSlip> findByCountryCode3(String countryCode) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<CargoSlip> findByPerilCode(String perilCode) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoSlip> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoSlip> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoSlip> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSlip> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoSlip> findByContactEmail(String contactEmail) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoSlip> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<CargoSlip> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoSlip> findByCountryCode4(String countryCode) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<CargoSlip> findByInsuredName3(String insuredName) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoSlip> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoSlip> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoSlip> findBySlipNo4(String slipNo) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<CargoSlip> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoSlip> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoSlip> findByCargoRef(String cargoRef) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoSlip> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoSlip> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoSlip> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoSlip> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoSlip> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoSlip> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoSlip> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoSlip> findByCountryCode5(String countryCode) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSlip> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoSlip> findByContactEmail5(String contactEmail) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoSlip> findByContactEmail6(String contactEmail) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoSlip> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoSlip> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoSlip> findByCargoRef2(String cargoRef) {
        String sql = "SELECT SLIP_NO, CARGO_REF, COUNTRY_CODE, CANCELLED_FLAG, INSURED_NAME FROM QNM.CARGO_SLIP WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

}
