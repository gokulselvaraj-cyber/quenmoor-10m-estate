/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPremiumRepository - generated from the policy administration domain model; maintained by hand since 1994-09-22.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates project premium ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2007-03-08
 */
@Repository
public class ProjectPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectPremium> MAPPER = (rs, row) -> {
        ProjectPremium entity = new ProjectPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public ProjectPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectPremium> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectPremium> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectPremium> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectPremium> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectPremium> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectPremium> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectPremium> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findByProjectRef(String projectRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPremium> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectPremium> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPremium> findByProjectRef2(String projectRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPremium> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<ProjectPremium> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectPremium> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<ProjectPremium> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPremium> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPremium> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectPremium> findByCargoClass(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectPremium> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findByProjectRef3(String projectRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPremium> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findByProjectRef4(String projectRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPremium> findByPremiumNo3(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<ProjectPremium> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findByPremiumNo4(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<ProjectPremium> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectPremium> findByPremiumNo5(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<ProjectPremium> findByProjectRef5(String projectRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPremium> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPremium> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPremium> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectPremium> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectPremium> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPremium> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectPremium> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectPremium> findByPremiumNo6(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<ProjectPremium> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPremium> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectPremium> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPremium> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPremium> findByProjectRef6(String projectRef) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPremium> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPremium> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectPremium> findByCargoClass5(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, PROJECT_REF, LIEN_FLAG, NET_AMOUNT, SURVEYOR_REF FROM QNM.PROJECT_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
