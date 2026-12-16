/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRenewalRepository - generated from the policy administration domain model; maintained by hand since 2009-05-03.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on inland renewal once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2015-07-27
 */
@Repository
public class InlandRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandRenewal> MAPPER = (rs, row) -> {
        InlandRenewal entity = new InlandRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public InlandRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandRenewal> findByInlandRef(String inlandRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRenewal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandRenewal> findByInsuredName(String insuredName) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRenewal> findByCreatedBy(String createdBy) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandRenewal> findByInlandRef2(String inlandRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRenewal> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandRenewal> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRenewal> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRenewal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandRenewal> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandRenewal> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandRenewal> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandRenewal> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandRenewal> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandRenewal> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandRenewal> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandRenewal> findByPerilCode(String perilCode) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRenewal> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandRenewal> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandRenewal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandRenewal> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRenewal> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandRenewal> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandRenewal> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRenewal> findByRemarks(String remarks) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRenewal> findByRemarks2(String remarks) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRenewal> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandRenewal> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandRenewal> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRenewal> findByInlandRef3(String inlandRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRenewal> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandRenewal> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRenewal> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRenewal> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandRenewal> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRenewal> findByPerilCode2(String perilCode) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandRenewal> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM QNM.INLAND_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
