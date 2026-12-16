/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectExcessRepository - generated from the policy administration domain model; maintained by hand since 2024-10-14.
 */
package com.quenmoor.claims.project;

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
 * Component that reverses project excess for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-07-27
 */
@Repository
public class ProjectExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectExcess> MAPPER = (rs, row) -> {
        ProjectExcess entity = new ProjectExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public ProjectExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectExcess> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectExcess> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectExcess> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectExcess> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectExcess> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByContainerCount(int containerCount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectExcess> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectExcess> findByContainerCount2(int containerCount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectExcess> findByContainerCount3(int containerCount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectExcess> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectExcess> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectExcess> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectExcess> findByStatusCode(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectExcess> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectExcess> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByContainerCount4(int containerCount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectExcess> findByProjectRef(String projectRef) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectExcess> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectExcess> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectExcess> findByStatusCode3(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByContainerCount5(int containerCount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectExcess> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectExcess> findByContactEmail3(String contactEmail) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectExcess> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectExcess> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectExcess> findByStatusCode4(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ProjectExcess> findByProjectRef2(String projectRef) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectExcess> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectExcess> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectExcess> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectExcess> findByStatusCode5(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByContactEmail4(String contactEmail) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectExcess> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectExcess> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByContactEmail5(String contactEmail) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectExcess> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectExcess> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ProjectExcess> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectExcess> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectExcess> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectExcess> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectExcess> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectExcess> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectExcess> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectExcess> findByStatusCode6(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ProjectExcess> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectExcess> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectExcess> findByStatusCode7(String statusCode) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExcess> findByProjectRef3(String projectRef) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ProjectExcess> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectExcess> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM QNM.PROJECT_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
