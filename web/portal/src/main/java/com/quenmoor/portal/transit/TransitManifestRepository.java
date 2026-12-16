/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitManifestRepository - generated from the policy administration domain model; maintained by hand since 2023-02-19.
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
 * Component that reverses transit manifest once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2002-10-02
 */
@Repository
public class TransitManifestRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitManifest> MAPPER = (rs, row) -> {
        TransitManifest entity = new TransitManifest();
        entity.setManifestNo(rs.getString("MANIFEST_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public TransitManifestRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitManifest> findByCargoClass(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitManifest> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitManifest> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findByPriority(int priority) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitManifest> findByManifestNo(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<TransitManifest> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitManifest> findByContainerCount(int containerCount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitManifest> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitManifest> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitManifest> findByCountryCode(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByCargoClass2(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitManifest> findByCountryCode2(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitManifest> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByManifestNo2(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<TransitManifest> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitManifest> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitManifest> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByCountryCode3(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByCargoClass3(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitManifest> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByCountryCode4(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitManifest> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitManifest> findByCargoClass4(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitManifest> findByManifestNo3(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<TransitManifest> findByPriority2(int priority) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitManifest> findByCargoClass5(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitManifest> findByManifestNo4(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<TransitManifest> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitManifest> findByCountryCode5(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findByContainerCount2(int containerCount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitManifest> findByTransitRef(String transitRef) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitManifest> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitManifest> findByPriority3(int priority) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitManifest> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findByCountryCode6(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitManifest> findByCargoClass6(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitManifest> findByContainerCount3(int containerCount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitManifest> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitManifest> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitManifest> findByCountryCode7(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByCountryCode8(String countryCode) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitManifest> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByContainerCount4(int containerCount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitManifest> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitManifest> findByContainerCount5(int containerCount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitManifest> findByTransitRef2(String transitRef) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitManifest> findBySumInsured9(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitManifest> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitManifest> findBySumInsured10(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitManifest> findByPriority4(int priority) {
        String sql = "SELECT MANIFEST_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, CONTAINER_COUNT FROM QNM.TRANSIT_MANIFEST WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
