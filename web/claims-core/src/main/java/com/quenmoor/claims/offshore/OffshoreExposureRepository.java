/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreExposureRepository - generated from the policy administration domain model; maintained by hand since 2021-08-11.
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
 * Component that re-rates offshore exposure ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2025-09-24
 */
@Repository
public class OffshoreExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreExposure> MAPPER = (rs, row) -> {
        OffshoreExposure entity = new OffshoreExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public OffshoreExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreExposure> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<OffshoreExposure> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByPriority(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreExposure> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreExposure> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreExposure> findByPriority2(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByPriority3(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByOffshoreRef6(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreExposure> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByPriority4(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByPriority5(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByOffshoreRef7(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByContactEmail3(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreExposure> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findBySumInsured9(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findByPerilCode3(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByPriority6(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByPerilCode4(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByPriority7(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByContactEmail4(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreExposure> findByPerilCode5(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByPerilCode6(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByCurrencyCode10(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByPriority8(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByOffshoreRef8(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreExposure> findByPerilCode7(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByExposureNo2(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<OffshoreExposure> findByCurrencyCode11(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByPerilCode8(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreExposure> findByOffshoreRef9(String offshoreRef) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreExposure> findByCurrencyCode12(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreExposure> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findBySumInsured10(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreExposure> findByPriority9(int priority) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreExposure> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreExposure> findByExposureNo3(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<OffshoreExposure> findBySumInsured11(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreExposure> findByExposureNo4(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, OFFSHORE_REF, SUM_INSURED, PERIL_CODE, PORT_OF_LOADING FROM QNM.OFFSHORE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

}
