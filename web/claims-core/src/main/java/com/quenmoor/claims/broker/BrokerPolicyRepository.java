/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPolicyRepository - generated from the policy administration domain model; maintained by hand since 2009-03-27.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses broker policy when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2011-02-26
 */
@Repository
public class BrokerPolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerPolicy> MAPPER = (rs, row) -> {
        BrokerPolicy entity = new BrokerPolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public BrokerPolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerPolicy> findByCargoClass(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByInsuredName(String insuredName) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPolicy> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByPerilCode(String perilCode) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPolicy> findByQuantity(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPolicy> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPolicy> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByCreatedBy(String createdBy) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPolicy> findByPolicyNo(String policyNo) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<BrokerPolicy> findByPerilCode2(String perilCode) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPolicy> findByBrokerRef(String brokerRef) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPolicy> findByContactEmail(String contactEmail) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerPolicy> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByPolicyNo2(String policyNo) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<BrokerPolicy> findByStatusCode(String statusCode) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerPolicy> findByCargoClass2(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByQuantity2(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByStatusCode2(String statusCode) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerPolicy> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPolicy> findByCargoClass3(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByPolicyNo3(String policyNo) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<BrokerPolicy> findByCreatedBy2(String createdBy) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPolicy> findByRemarks(String remarks) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerPolicy> findByRemarks2(String remarks) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerPolicy> findByInsuredName2(String insuredName) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPolicy> findByPolicyNo4(String policyNo) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<BrokerPolicy> findByQuantity3(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByCargoClass4(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByCargoClass5(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPolicy> findByRemarks3(String remarks) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerPolicy> findByCargoClass6(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByContactEmail2(String contactEmail) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerPolicy> findByQuantity4(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByCreatedBy3(String createdBy) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPolicy> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPolicy> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByRemarks4(String remarks) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerPolicy> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPolicy> findByLineCount(int lineCount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerPolicy> findByQuantity5(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPolicy> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPolicy> findByQuantity6(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByStatusCode3(String statusCode) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerPolicy> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPolicy> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByQuantity7(int quantity) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPolicy> findByContactEmail3(String contactEmail) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerPolicy> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPolicy> findByCreatedBy4(String createdBy) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPolicy> findByStatusCode4(String statusCode) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerPolicy> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPolicy> findByCargoClass7(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByRemarks5(String remarks) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerPolicy> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPolicy> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPolicy> findByCreatedBy5(String createdBy) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPolicy> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPolicy> findByInsuredName3(String insuredName) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPolicy> findByCreatedBy6(String createdBy) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPolicy> findByCargoClass8(String cargoClass) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPolicy> findByInsuredName4(String insuredName) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPolicy> findByPolicyNo5(String policyNo) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<BrokerPolicy> findByLineCount2(int lineCount) {
        String sql = "SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM QNM.BROKER_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
