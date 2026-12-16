/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullReferralRepository - generated from the policy administration domain model; maintained by hand since 2012-12-26.
 */
package com.quenmoor.portal.hull;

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
 * Component that re-rates hull referral for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2020-08-07
 */
@Repository
public class HullReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullReferral> MAPPER = (rs, row) -> {
        HullReferral entity = new HullReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public HullReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullReferral> findByBrokerRef(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullReferral> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReferral> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<HullReferral> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReferral> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullReferral> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByHullRef(String hullRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReferral> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<HullReferral> findByHullRef2(String hullRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReferral> findByCargoClass(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullReferral> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReferral> findByCargoClass2(String cargoClass) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullReferral> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullReferral> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullReferral> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullReferral> findByStatusCode(String statusCode) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReferral> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullReferral> findByReferralNo3(String referralNo) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<HullReferral> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReferral> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReferral> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByReferralNo4(String referralNo) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<HullReferral> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullReferral> findByStatusCode2(String statusCode) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReferral> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByHullRef3(String hullRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReferral> findByStatusCode3(String statusCode) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReferral> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReferral> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullReferral> findByHullRef4(String hullRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReferral> findByHullRef5(String hullRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReferral> findByHullRef6(String hullRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReferral> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullReferral> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullReferral> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullReferral> findByReferralNo5(String referralNo) {
        String sql = "SELECT REFERRAL_NO, HULL_REF, STATUS_CODE, BROKER_REF, SUM_INSURED FROM QNM.HULL_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

}
