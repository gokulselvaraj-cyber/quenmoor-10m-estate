/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDocumentRepository - generated from the policy administration domain model; maintained by hand since 2000-09-27.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses reinsurance document for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2006-10-17
 */
@Repository
public class ReinsuranceDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceDocument> MAPPER = (rs, row) -> {
        ReinsuranceDocument entity = new ReinsuranceDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public ReinsuranceDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceDocument> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDocument> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceDocument> findByTreatyRef(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceDocument> findByPerilCode(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceDocument> findByPerilCode2(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceDocument> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDocument> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceDocument> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceDocument> findByContactEmail(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceDocument> findByDocumentNo3(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByDocumentNo4(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDocument> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDocument> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceDocument> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDocument> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDocument> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDocument> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceDocument> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceDocument> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByDocumentNo5(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByDocumentNo6(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg9(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg10(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByGrossWeightKg11(BigDecimal grossWeightKg) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceDocument> findByDocumentNo7(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<ReinsuranceDocument> findByContactEmail2(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, REINSURANCE_REF, BROKER_REF, RESERVE_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
