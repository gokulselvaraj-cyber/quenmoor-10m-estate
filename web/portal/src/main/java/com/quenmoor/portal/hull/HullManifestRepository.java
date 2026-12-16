/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullManifestRepository - generated from the policy administration domain model; maintained by hand since 2016-03-06.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull manifest for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2023-10-23
 */
@Repository
public class HullManifestRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullManifest> MAPPER = (rs, row) -> {
        HullManifest entity = new HullManifest();
        entity.setManifestNo(rs.getString("MANIFEST_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public HullManifestRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullManifest> findByManifestNo(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByInsuredName(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullManifest> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullManifest> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullManifest> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findByHullRef(String hullRef) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullManifest> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findByManifestNo2(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByQuantity(int quantity) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullManifest> findByManifestNo3(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByQuantity2(int quantity) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullManifest> findByHullRef2(String hullRef) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullManifest> findByStatusCode(String statusCode) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullManifest> findByInsuredName2(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullManifest> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findByQuantity3(int quantity) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullManifest> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findByHullRef3(String hullRef) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullManifest> findByManifestNo4(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findByManifestNo5(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByInsuredName3(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullManifest> findByLineCount(int lineCount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullManifest> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findByInsuredName4(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullManifest> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findByManifestNo6(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByLineCount2(int lineCount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullManifest> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullManifest> findByHullRef4(String hullRef) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullManifest> findByLineCount3(int lineCount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullManifest> findByHullRef5(String hullRef) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullManifest> findByQuantity4(int quantity) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullManifest> findByManifestNo7(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<HullManifest> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullManifest> findByInsuredName5(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullManifest> findByStatusCode2(String statusCode) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullManifest> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullManifest> findByInsuredName6(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullManifest> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullManifest> findByInsuredName7(String insuredName) {
        String sql = "SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM QNM.HULL_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
