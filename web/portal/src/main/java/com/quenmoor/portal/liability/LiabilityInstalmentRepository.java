/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2010-03-26.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates liability instalment for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-11-12
 */
@Repository
public class LiabilityInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityInstalment> MAPPER = (rs, row) -> {
        LiabilityInstalment entity = new LiabilityInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public LiabilityInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityInstalment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInstalment> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInstalment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityInstalment> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInstalment> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInstalment> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByContainerCount(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInstalment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityInstalment> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityInstalment> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInstalment> findByContainerCount5(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityInstalment> findByRemarks(String remarks) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityInstalment> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByContainerCount6(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityInstalment> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityInstalment> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInstalment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInstalment> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInstalment> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInstalment> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInstalment> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityInstalment> findByInstalmentNo5(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityInstalment> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityInstalment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInstalment> findByRemarks2(String remarks) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityInstalment> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityInstalment> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityInstalment> findByRemarks3(String remarks) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityInstalment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityInstalment> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityInstalment> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityInstalment> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInstalment> findByInstalmentNo6(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByRemarks4(String remarks) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityInstalment> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInstalment> findByInstalmentNo7(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByContainerCount7(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByCreatedBy4(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInstalment> findByContainerCount8(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByCreatedBy5(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInstalment> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityInstalment> findByCargoClass4(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInstalment> findByCargoClass5(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityInstalment> findByInstalmentNo8(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<LiabilityInstalment> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityInstalment> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityInstalment> findByContainerCount9(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInstalment> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityInstalment> findByCreatedBy6(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityInstalment> findByContainerCount10(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, LIABILITY_REF, CARGO_CLASS, BROKER_REF, REMARKS FROM QNM.LIABILITY_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
