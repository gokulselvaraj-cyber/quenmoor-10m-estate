/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityLimitRepository - generated from the policy administration domain model; maintained by hand since 1997-10-26.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates liability limit for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2020-03-05
 */
@Repository
public class LiabilityLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityLimit> MAPPER = (rs, row) -> {
        LiabilityLimit entity = new LiabilityLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public LiabilityLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityLimit> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityLimit> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<LiabilityLimit> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityLimit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityLimit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityLimit> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityLimit> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLimit> findByContainerCount(int containerCount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityLimit> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityLimit> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLimit> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLimit> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLimit> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityLimit> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<LiabilityLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<LiabilityLimit> findByCountryCode(String countryCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLimit> findByCargoClass(String cargoClass) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLimit> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLimit> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLimit> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLimit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityLimit> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityLimit> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityLimit> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLimit> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityLimit> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityLimit> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityLimit> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityLimit> findByContainerCount2(int containerCount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityLimit> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLimit> findByCargoClass4(String cargoClass) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLimit> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityLimit> findByCountryCode2(String countryCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLimit> findByLimitNo4(String limitNo) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<LiabilityLimit> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityLimit> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLimit> findByCountryCode3(String countryCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLimit> findByContainerCount3(int containerCount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityLimit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityLimit> findByCargoClass5(String cargoClass) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLimit> findByCountryCode4(String countryCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLimit> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityLimit> findByContainerCount4(int containerCount) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityLimit> findByCountryCode5(String countryCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLimit> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityLimit> findByLimitNo5(String limitNo) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<LiabilityLimit> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT LIMIT_NO, LIABILITY_REF, CARGO_CLASS, COUNTRY_CODE, VOYAGE_REF FROM QNM.LIABILITY_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
