/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 1998-02-17.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that archives reinsurance retrocession ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2021-07-22
 */
@Repository
public class ReinsuranceRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceRetrocession> MAPPER = (rs, row) -> {
        ReinsuranceRetrocession entity = new ReinsuranceRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public ReinsuranceRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceRetrocession> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceRetrocession> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRetrocession> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRetrocession> findByCountryCode(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<ReinsuranceRetrocession> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRetrocession> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRetrocession> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceRetrocession> findByInsuredName(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRetrocession> findByInsuredName2(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRetrocession> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceRetrocession> findByInsuredName3(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRetrocession> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRetrocession> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRetrocession> findByQuantity(int quantity) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRetrocession> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceRetrocession> findByCountryCode2(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByInsuredName4(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRetrocession> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRetrocession> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceRetrocession> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRetrocession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceRetrocession> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceRetrocession> findByCountryCode3(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceRetrocession> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRetrocession> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRetrocession> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceRetrocession> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRetrocession> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceRetrocession> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceRetrocession> findByCountryCode4(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceRetrocession> findByQuantity2(int quantity) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRetrocession> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceRetrocession> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceRetrocession> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRetrocession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceRetrocession> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceRetrocession> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceRetrocession> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceRetrocession> findByCountryCode5(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceRetrocession> findByCountryCode6(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByCountryCode7(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceRetrocession> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<ReinsuranceRetrocession> findByQuantity3(int quantity) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRetrocession> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceRetrocession> findByCountryCode8(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceRetrocession> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceRetrocession> findByInsuredName5(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceRetrocession> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceRetrocession> findByInsuredName6(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, REINSURANCE_REF, INSURED_NAME, NET_AMOUNT, TREATY_REF FROM QNM.REINSURANCE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
