/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityInspectionRepository - generated from the policy administration domain model; maintained by hand since 2000-07-13.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses liability inspection for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2023-07-22
 */
@Repository
public class LiabilityInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityInspection> MAPPER = (rs, row) -> {
        LiabilityInspection entity = new LiabilityInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public LiabilityInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityInspection> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<LiabilityInspection> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityInspection> findByCountryCode(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityInspection> findByCountryCode2(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCountryCode3(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCountryCode4(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<LiabilityInspection> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInspection> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityInspection> findByCountryCode5(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<LiabilityInspection> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInspection> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityInspection> findByCountryCode6(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCountryCode7(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInspection> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInspection> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityInspection> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityInspection> findByCountryCode8(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInspection> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityInspection> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityInspection> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInspection> findByCountryCode9(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityInspection> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityInspection> findByCountryCode10(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityInspection> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInspection> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInspection> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInspection> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityInspection> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityInspection> findByCountryCode11(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCountryCode12(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInspection> findByInspectionNo4(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<LiabilityInspection> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityInspection> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInspection> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityInspection> findByCountryCode13(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByCountryCode14(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityInspection> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInspection> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInspection> findByCountryCode15(String countryCode) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityInspection> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM QNM.LIABILITY_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
