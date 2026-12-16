/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPaymentRepository - generated from the policy administration domain model; maintained by hand since 2021-09-05.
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
 * Component that re-rates broker payment so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2023-01-12
 */
@Repository
public class BrokerPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerPayment> MAPPER = (rs, row) -> {
        BrokerPayment entity = new BrokerPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public BrokerPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerPayment> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPayment> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerPayment> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerPayment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<BrokerPayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<BrokerPayment> findByPerilCode(String perilCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPayment> findByCountryCode(String countryCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPayment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPayment> findByQuantity(int quantity) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPayment> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerPayment> findByQuantity2(int quantity) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPayment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerPayment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByQuantity3(int quantity) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPayment> findByPerilCode2(String perilCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPayment> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerPayment> findByPerilCode3(String perilCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPayment> findByInsuredName(String insuredName) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPayment> findByCountryCode2(String countryCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPayment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPayment> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerPayment> findByCountryCode3(String countryCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPayment> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerPayment> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerPayment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPayment> findByPaymentNo3(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<BrokerPayment> findByCountryCode4(String countryCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPayment> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPayment> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerPayment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPayment> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerPayment> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerPayment> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findByCountryCode5(String countryCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerPayment> findByInsuredName2(String insuredName) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPayment> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPayment> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPayment> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPayment> findByQuantity4(int quantity) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPayment> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findByInsuredName3(String insuredName) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPayment> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPayment> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerPayment> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerPayment> findByQuantity5(int quantity) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerPayment> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerPayment> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPayment> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPayment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerPayment> findByPaymentNo4(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<BrokerPayment> findByPerilCode4(String perilCode) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPayment> findByQuantity6(int quantity) {
        String sql = "SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM QNM.BROKER_PAYMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
