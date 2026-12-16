/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPerilRepository - generated from the policy administration domain model; maintained by hand since 2018-09-13.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags broker peril for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2012-02-27
 */
@Repository
public class BrokerPerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerPeril> MAPPER = (rs, row) -> {
        BrokerPeril entity = new BrokerPeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public BrokerPerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerPeril> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPeril> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPeril> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerPeril> findByInsuredName(String insuredName) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPeril> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPeril> findByCountryCode(String countryCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPeril> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPeril> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPeril> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByInsuredName2(String insuredName) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPeril> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPeril> findByQuantity(int quantity) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPeril> findByQuantity2(int quantity) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPeril> findByInsuredName3(String insuredName) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPeril> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPeril> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPeril> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPeril> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPeril> findByPerilCode(String perilCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPeril> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPeril> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPeril> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerPeril> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerPeril> findByCountryCode2(String countryCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPeril> findByCountryCode3(String countryCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPeril> findByPerilCode2(String perilCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPeril> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByCountryCode4(String countryCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPeril> findByCountryCode5(String countryCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPeril> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerPeril> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPeril> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPeril> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerPeril> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPeril> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<BrokerPeril> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPeril> findByInsuredName4(String insuredName) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<BrokerPeril> findByPerilCode3(String perilCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPeril> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPeril> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByQuantity3(int quantity) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPeril> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerPeril> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPeril> findByPerilCode4(String perilCode) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPeril> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerPeril> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPeril> findByContactEmail(String contactEmail) {
        String sql = "SELECT PERIL_NO, BROKER_REF, EXPIRY_DATE, PORT_OF_DISCHARGE, APPROVED_FLAG FROM QNM.BROKER_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
