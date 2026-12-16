/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 1997-05-15.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles marine retrocession for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2013-12-28
 */
@Repository
public class MarineRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineRetrocession> MAPPER = (rs, row) -> {
        MarineRetrocession entity = new MarineRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public MarineRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineRetrocession> findByCountryCode(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineRetrocession> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRetrocession> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRetrocession> findByCountryCode2(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineRetrocession> findByRemarks(String remarks) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRetrocession> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRetrocession> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRetrocession> findByRemarks2(String remarks) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<MarineRetrocession> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRetrocession> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRetrocession> findByCreatedBy(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRetrocession> findByInsuredName(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<MarineRetrocession> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByInsuredName2(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRetrocession> findByMarineRef(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByInsuredName3(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRetrocession> findByCountryCode3(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineRetrocession> findByRetrocessionNo3(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<MarineRetrocession> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRetrocession> findByInsuredName4(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRetrocession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findByRemarks3(String remarks) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRetrocession> findByRetrocessionNo4(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<MarineRetrocession> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRetrocession> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRetrocession> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRetrocession> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRetrocession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findByMarineRef2(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findByInsuredName5(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRetrocession> findByMarineRef3(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRetrocession> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRetrocession> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRetrocession> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRetrocession> findByRemarks4(String remarks) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRetrocession> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRetrocession> findByRemarks5(String remarks) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineRetrocession> findByInsuredName6(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRetrocession> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRetrocession> findByMarineRef4(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByCountryCode4(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineRetrocession> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRetrocession> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findByRetrocessionNo5(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<MarineRetrocession> findByMarineRef5(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRetrocession> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByMarineRef6(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRetrocession> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRetrocession> findByCountryCode5(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineRetrocession> findByMarineRef7(String marineRef) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRetrocession> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRetrocession> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT RETROCESSION_NO, MARINE_REF, TREATY_REF, INSURED_NAME, LIEN_FLAG FROM QNM.MARINE_RETROCESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
