/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRateRepository - generated from the policy administration domain model; maintained by hand since 2008-01-25.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses offshore rate for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2014-11-26
 */
@Repository
public class OffshoreRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreRate> MAPPER = (rs, row) -> {
        OffshoreRate entity = new OffshoreRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public OffshoreRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreRate> findByPerilCode(String perilCode) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<OffshoreRate> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreRate> findByVesselName(String vesselName) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreRate> findByInsuredName(String insuredName) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreRate> findByInsuredName2(String insuredName) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreRate> findByInsuredName3(String insuredName) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreRate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<OffshoreRate> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreRate> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreRate> findByContainerCount(int containerCount) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreRate> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreRate> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreRate> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreRate> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreRate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreRate> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreRate> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreRate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<OffshoreRate> findByPerilCode2(String perilCode) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreRate> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreRate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreRate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreRate> findByContainerCount2(int containerCount) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<OffshoreRate> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RATE_NO, OFFSHORE_REF, CONTAINER_COUNT, SURVEYOR_REF, PRIORITY FROM QNM.OFFSHORE_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
