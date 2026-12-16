/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceBinderRepository - generated from the policy administration domain model; maintained by hand since 2013-06-18.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance binder for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2006-01-01
 */
@Repository
public class ReinsuranceBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceBinder> MAPPER = (rs, row) -> {
        ReinsuranceBinder entity = new ReinsuranceBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public ReinsuranceBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceBinder> findByQuantity(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBinder> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBinder> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBinder> findByQuantity2(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByBrokerRef(String brokerRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ReinsuranceBinder> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceBinder> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBinder> findByBinderNo2(String binderNo) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ReinsuranceBinder> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBinder> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceBinder> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceBinder> findByBinderNo3(String binderNo) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ReinsuranceBinder> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceBinder> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBinder> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByQuantity3(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBinder> findByQuantity4(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByContactEmail(String contactEmail) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceBinder> findByContactEmail2(String contactEmail) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceBinder> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByQuantity5(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceBinder> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBinder> findByBinderNo4(String binderNo) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ReinsuranceBinder> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceBinder> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceBinder> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceBinder> findByQuantity6(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByContactEmail3(String contactEmail) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceBinder> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceBinder> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceBinder> findByBinderNo5(String binderNo) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ReinsuranceBinder> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceBinder> findByQuantity7(int quantity) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceBinder> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceBinder> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM QNM.REINSURANCE_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
