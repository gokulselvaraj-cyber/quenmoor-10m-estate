/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2006-05-28.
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
 * Component that reverses transit deductible for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2016-11-22
 */
@Repository
public class TransitDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitDeductible> MAPPER = (rs, row) -> {
        TransitDeductible entity = new TransitDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public TransitDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitDeductible> findByTransitRef(String transitRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDeductible> findByCargoClass(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitDeductible> findByQuantity(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDeductible> findByVoyageRef(String voyageRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitDeductible> findByQuantity2(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDeductible> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDeductible> findByContactEmail(String contactEmail) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitDeductible> findByTransitRef2(String transitRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDeductible> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDeductible> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDeductible> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDeductible> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDeductible> findByQuantity3(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDeductible> findByCreatedBy(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitDeductible> findByTransitRef3(String transitRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDeductible> findByDeductibleNo(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<TransitDeductible> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDeductible> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitDeductible> findByCreatedBy2(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitDeductible> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitDeductible> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDeductible> findByCreatedBy3(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitDeductible> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDeductible> findByTransitRef4(String transitRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDeductible> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitDeductible> findByQuantity4(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDeductible> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDeductible> findByQuantity5(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitDeductible> findByTransitRef5(String transitRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDeductible> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDeductible> findByCargoClass2(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitDeductible> findByDeductibleNo2(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<TransitDeductible> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitDeductible> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitDeductible> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitDeductible> findByCreatedBy4(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitDeductible> findByQuantity6(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, TRANSIT_REF, CARGO_CLASS, EFFECTIVE_DATE, SUM_INSURED FROM QNM.TRANSIT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
