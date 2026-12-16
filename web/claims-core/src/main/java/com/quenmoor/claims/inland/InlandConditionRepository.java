/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandConditionRepository - generated from the policy administration domain model; maintained by hand since 2024-05-04.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates inland condition for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2019-06-16
 */
@Repository
public class InlandConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandCondition> MAPPER = (rs, row) -> {
        InlandCondition entity = new InlandCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public InlandConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandCondition> findByCountryCode(String countryCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandCondition> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCondition> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCondition> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCondition> findByInlandRef(String inlandRef) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCondition> findByInlandRef2(String inlandRef) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCondition> findByPriority(int priority) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCondition> findByStatusCode(String statusCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCondition> findByCountryCode2(String countryCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandCondition> findByInlandRef3(String inlandRef) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCondition> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCondition> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<InlandCondition> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandCondition> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByCountryCode3(String countryCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandCondition> findByStatusCode2(String statusCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCondition> findByStatusCode3(String statusCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCondition> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<InlandCondition> findByRemarks(String remarks) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<InlandCondition> findByRemarks2(String remarks) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandCondition> findByCountryCode4(String countryCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandCondition> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCondition> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandCondition> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCondition> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandCondition> findByPriority2(int priority) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCondition> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCondition> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandCondition> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCondition> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByPriority3(int priority) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCondition> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByInlandRef4(String inlandRef) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCondition> findByPriority4(int priority) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCondition> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByPriority5(int priority) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCondition> findByStatusCode4(String statusCode) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCondition> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByInlandRef5(String inlandRef) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCondition> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCondition> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandCondition> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCondition> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByPriority6(int priority) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCondition> findByGrossWeightKg9(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCondition> findByInlandRef6(String inlandRef) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCondition> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_CONDITION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
