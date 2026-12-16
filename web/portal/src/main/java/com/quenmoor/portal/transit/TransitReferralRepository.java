/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReferralRepository - generated from the policy administration domain model; maintained by hand since 2012-09-12.
 */
package com.quenmoor.portal.transit;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves transit referral when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1995-09-27
 */
@Repository
public class TransitReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitReferral> MAPPER = (rs, row) -> {
        TransitReferral entity = new TransitReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public TransitReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitReferral> findByCargoClass(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReferral> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByCargoClass2(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<TransitReferral> findByPriority(int priority) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitReferral> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitReferral> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReferral> findByTransitRef(String transitRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReferral> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReferral> findByTransitRef2(String transitRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReferral> findByVoyageRef(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReferral> findByTransitRef3(String transitRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<TransitReferral> findByTransitRef4(String transitRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReferral> findByInsuredName(String insuredName) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitReferral> findByPriority2(int priority) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitReferral> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReferral> findByReferralNo3(String referralNo) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<TransitReferral> findByBrokerRef(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReferral> findByCargoClass3(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReferral> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByReferralNo4(String referralNo) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<TransitReferral> findByCargoClass4(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReferral> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReferral> findByPriority3(int priority) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitReferral> findByInsuredName2(String insuredName) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitReferral> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitReferral> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReferral> findByCountryCode(String countryCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReferral> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReferral> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByCountryCode2(String countryCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReferral> findByCargoClass5(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReferral> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReferral> findByCountryCode3(String countryCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReferral> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReferral> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitReferral> findByLienFlag9(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitReferral> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReferral> findByPriority4(int priority) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitReferral> findByInsuredName3(String insuredName) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitReferral> findByLineCount(int lineCount) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitReferral> findByLineCount2(int lineCount) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitReferral> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitReferral> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReferral> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitReferral> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReferral> findByCountryCode4(String countryCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReferral> findByPriority5(int priority) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitReferral> findByTransitRef5(String transitRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReferral> findByCargoClass6(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReferral> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReferral> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReferral> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitReferral> findByInsuredName4(String insuredName) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitReferral> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReferral> findByInsuredName5(String insuredName) {
        String sql = "SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM QNM.TRANSIT_REFERRAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
