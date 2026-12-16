/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandLimitRepository - generated from the policy administration domain model; maintained by hand since 2023-06-04.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens inland limit for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2022-06-11
 */
@Repository
public class InlandLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandLimit> MAPPER = (rs, row) -> {
        InlandLimit entity = new InlandLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public InlandLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandLimit> findByInsuredName(String insuredName) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandLimit> findByInsuredName2(String insuredName) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandLimit> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandLimit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandLimit> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandLimit> findByPriority(int priority) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLimit> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandLimit> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLimit> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandLimit> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandLimit> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandLimit> findByPriority2(int priority) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<InlandLimit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<InlandLimit> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandLimit> findByStatusCode(String statusCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<InlandLimit> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandLimit> findByStatusCode2(String statusCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLimit> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandLimit> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandLimit> findByInlandRef(String inlandRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLimit> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLimit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandLimit> findByInsuredName3(String insuredName) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandLimit> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandLimit> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandLimit> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandLimit> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandLimit> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLimit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandLimit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandLimit> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandLimit> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandLimit> findByInsuredName4(String insuredName) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandLimit> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLimit> findByPriority3(int priority) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLimit> findByCreatedBy(String createdBy) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandLimit> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLimit> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandLimit> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandLimit> findByPriority4(int priority) {
        String sql = "SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.INLAND_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
