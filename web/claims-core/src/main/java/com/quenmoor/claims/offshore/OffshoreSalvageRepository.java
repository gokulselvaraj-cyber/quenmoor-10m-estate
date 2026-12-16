/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreSalvageRepository - generated from the policy administration domain model; maintained by hand since 2015-05-13.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads offshore salvage for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2025-12-09
 */
@Repository
public class OffshoreSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreSalvage> MAPPER = (rs, row) -> {
        OffshoreSalvage entity = new OffshoreSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public OffshoreSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreSalvage> findByPriority(int priority) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreSalvage> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreSalvage> findByInsuredName(String insuredName) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreSalvage> findByPriority2(int priority) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreSalvage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreSalvage> findByPriority3(int priority) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreSalvage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreSalvage> findByRemarks(String remarks) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreSalvage> findByCountryCode(String countryCode) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<OffshoreSalvage> findByPerilCode(String perilCode) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreSalvage> findByRemarks2(String remarks) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreSalvage> findByCountryCode2(String countryCode) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreSalvage> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreSalvage> findByQuantity(int quantity) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreSalvage> findByPerilCode2(String perilCode) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreSalvage> findByPerilCode3(String perilCode) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreSalvage> findByPriority4(int priority) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreSalvage> findByQuantity2(int quantity) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreSalvage> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreSalvage> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT SALVAGE_NO, OFFSHORE_REF, QUANTITY, GROSS_WEIGHT_KG, PERIL_CODE FROM QNM.OFFSHORE_SALVAGE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
