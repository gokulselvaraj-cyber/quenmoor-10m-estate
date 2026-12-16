/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineExposureRepository - generated from the policy administration domain model; maintained by hand since 2002-01-21.
 */
package com.quenmoor.claims.marine;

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
 * Component that posts marine exposure when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2013-05-11
 */
@Repository
public class MarineExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineExposure> MAPPER = (rs, row) -> {
        MarineExposure entity = new MarineExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public MarineExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineExposure> findByMarineRef(String marineRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExposure> findByMarineRef2(String marineRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExposure> findByContainerCount(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineExposure> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExposure> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineExposure> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExposure> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineExposure> findByMarineRef3(String marineRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<MarineExposure> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByCargoClass(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByCargoClass2(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findByQuantity(int quantity) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineExposure> findByContainerCount2(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineExposure> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineExposure> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineExposure> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineExposure> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineExposure> findByExposureNo2(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<MarineExposure> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineExposure> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineExposure> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExposure> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineExposure> findByCargoClass3(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByQuantity2(int quantity) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineExposure> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineExposure> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findByContainerCount3(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineExposure> findByContainerCount4(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineExposure> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByExposureNo3(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<MarineExposure> findByMarineRef4(String marineRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExposure> findByMarineRef5(String marineRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExposure> findByMarineRef6(String marineRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExposure> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExposure> findByQuantity3(int quantity) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineExposure> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByCargoClass4(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineExposure> findByCargoClass5(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByQuantity4(int quantity) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineExposure> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByPortOfLoading10(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByExposureNo4(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<MarineExposure> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExposure> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByCargoClass6(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExposure> findByCargoClass7(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineExposure> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExposure> findByPortOfLoading11(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineExposure> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineExposure> findByContainerCount5(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineExposure> findByContainerCount6(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineExposure> findByCargoClass8(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, MARINE_REF, PORT_OF_LOADING, TREATY_REF, SURVEYOR_REF FROM QNM.MARINE_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
