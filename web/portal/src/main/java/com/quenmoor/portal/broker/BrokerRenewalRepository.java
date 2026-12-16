/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRenewalRepository - generated from the policy administration domain model; maintained by hand since 2013-12-09.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads broker renewal for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2019-09-27
 */
@Repository
public class BrokerRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerRenewal> MAPPER = (rs, row) -> {
        BrokerRenewal entity = new BrokerRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public BrokerRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerRenewal> findByCreatedBy(String createdBy) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerRenewal> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByCountryCode(String countryCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRenewal> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRenewal> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRenewal> findByContainerCount(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByCountryCode2(String countryCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRenewal> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByContainerCount2(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByRemarks(String remarks) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRenewal> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRenewal> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerRenewal> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRenewal> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerRenewal> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByRemarks2(String remarks) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRenewal> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerRenewal> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByPerilCode(String perilCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerRenewal> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRenewal> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRenewal> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByRenewalNo(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<BrokerRenewal> findByContainerCount3(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerRenewal> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerRenewal> findByContainerCount4(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRenewal> findByPerilCode2(String perilCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerRenewal> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByContainerCount5(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerRenewal> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByContainerCount6(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerRenewal> findByRemarks3(String remarks) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRenewal> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRenewal> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRenewal> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerRenewal> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRenewal> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByContainerCount7(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRenewal> findByApprovedFlag9(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByCountryCode3(String countryCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRenewal> findByCountryCode4(String countryCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRenewal> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByRemarks4(String remarks) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRenewal> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerRenewal> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerRenewal> findByContainerCount8(int containerCount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerRenewal> findByRenewalNo2(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<BrokerRenewal> findByCountryCode5(String countryCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRenewal> findByApprovedFlag10(boolean approvedFlag) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerRenewal> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerRenewal> findByCountryCode6(String countryCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRenewal> findByRenewalNo3(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<BrokerRenewal> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerRenewal> findByPerilCode3(String perilCode) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerRenewal> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM QNM.BROKER_RENEWAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
