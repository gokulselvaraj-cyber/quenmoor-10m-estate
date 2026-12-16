/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitBinderRepository - generated from the policy administration domain model; maintained by hand since 2015-04-17.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads transit binder after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2008-02-03
 */
@Repository
public class TransitBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitBinder> MAPPER = (rs, row) -> {
        TransitBinder entity = new TransitBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public TransitBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitBinder> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitBinder> findByPriority(int priority) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitBinder> findByLineCount(int lineCount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitBinder> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<TransitBinder> findByCargoClass(String cargoClass) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitBinder> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBinder> findByCountryCode(String countryCode) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitBinder> findByTreatyRef(String treatyRef) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitBinder> findByContactEmail(String contactEmail) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitBinder> findByBinderNo2(String binderNo) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<TransitBinder> findByContactEmail2(String contactEmail) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitBinder> findByBinderNo3(String binderNo) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<TransitBinder> findByPriority2(int priority) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitBinder> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitBinder> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBinder> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBinder> findByPriority3(int priority) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitBinder> findByCargoClass2(String cargoClass) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitBinder> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitBinder> findByContactEmail3(String contactEmail) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitBinder> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBinder> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitBinder> findByTransitRef(String transitRef) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitBinder> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBinder> findByTransitRef2(String transitRef) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitBinder> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitBinder> findByContactEmail4(String contactEmail) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitBinder> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitBinder> findByContactEmail5(String contactEmail) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitBinder> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitBinder> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitBinder> findByBinderNo4(String binderNo) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<TransitBinder> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitBinder> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitBinder> findByContactEmail6(String contactEmail) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitBinder> findByCargoClass3(String cargoClass) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitBinder> findByCountryCode2(String countryCode) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitBinder> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitBinder> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBinder> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitBinder> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitBinder> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitBinder> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitBinder> findByPriority4(int priority) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitBinder> findByCargoClass4(String cargoClass) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitBinder> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitBinder> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM QNM.TRANSIT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
