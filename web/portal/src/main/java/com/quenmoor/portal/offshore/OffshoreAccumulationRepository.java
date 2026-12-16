/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2001-09-15.
 */
package com.quenmoor.portal.offshore;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags offshore accumulation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2004-10-17
 */
@Repository
public class OffshoreAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreAccumulation> MAPPER = (rs, row) -> {
        OffshoreAccumulation entity = new OffshoreAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public OffshoreAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAccumulation> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAccumulation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreAccumulation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreAccumulation> findByInsuredName(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByInsuredName2(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAccumulation> findByInsuredName3(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByInsuredName4(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByInsuredName5(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreAccumulation> findByCargoClass(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreAccumulation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreAccumulation> findByAccumulationNo5(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByInsuredName6(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreAccumulation> findByInsuredName7(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByAccumulationNo6(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAccumulation> findByAccumulationNo7(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreAccumulation> findByAccumulationNo8(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreAccumulation> findByAccumulationNo9(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAccumulation> findByAccumulationNo10(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAccumulation> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreAccumulation> findByInsuredName8(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByAccumulationNo11(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<OffshoreAccumulation> findByInsuredName9(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAccumulation> findByStatusCode(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreAccumulation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreAccumulation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreAccumulation> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAccumulation> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAccumulation> findByStatusCode2(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreAccumulation> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAccumulation> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAccumulation> findByInsuredName10(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByInsuredName11(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAccumulation> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreAccumulation> findByStatusCode3(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreAccumulation> findByStatusCode4(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreAccumulation> findByCargoClass5(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreAccumulation> findByInsuredName12(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByInsuredName13(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreAccumulation> findByInsuredName14(String insuredName) {
        String sql = "SELECT ACCUMULATION_NO, OFFSHORE_REF, CARGO_CLASS, SURVEYOR_REF, LIEN_FLAG FROM QNM.OFFSHORE_ACCUMULATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
