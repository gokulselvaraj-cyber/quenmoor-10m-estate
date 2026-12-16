/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCarrierRepository - generated from the policy administration domain model; maintained by hand since 2017-03-18.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull carrier after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2004-04-26
 */
@Repository
public class HullCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullCarrier> MAPPER = (rs, row) -> {
        HullCarrier entity = new HullCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public HullCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullCarrier> findByLineCount(int lineCount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullCarrier> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByInsuredName2(String insuredName) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullCarrier> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByCreatedBy(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<HullCarrier> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCarrier> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<HullCarrier> findByCargoClass(String cargoClass) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCarrier> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByLineCount2(int lineCount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCarrier> findByInsuredName3(String insuredName) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullCarrier> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByLineCount3(int lineCount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCarrier> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCarrier> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCarrier> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCarrier> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCarrier> findByHullRef(String hullRef) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCarrier> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCarrier> findByHullRef2(String hullRef) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCarrier> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCarrier> findByCarrierNo3(String carrierNo) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<HullCarrier> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCarrier> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCarrier> findByPerilCode(String perilCode) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullCarrier> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCarrier> findByCarrierNo4(String carrierNo) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<HullCarrier> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCarrier> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullCarrier> findByCreatedBy7(String createdBy) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCarrier> findByInsuredName4(String insuredName) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullCarrier> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByLineCount4(int lineCount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCarrier> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCarrier> findByHullRef3(String hullRef) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCarrier> findByCarrierNo5(String carrierNo) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<HullCarrier> findByLineCount5(int lineCount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCarrier> findByCarrierNo6(String carrierNo) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<HullCarrier> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByEffectiveDate10(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCarrier> findByEffectiveDate11(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullCarrier> findByInsuredName5(String insuredName) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullCarrier> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCarrier> findByPerilCode2(String perilCode) {
        String sql = "SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM QNM.HULL_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
