/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectContainerRepository - generated from the policy administration domain model; maintained by hand since 2013-04-27.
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
 * Component that posts project container for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2025-02-09
 */
@Repository
public class ProjectContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectContainer> MAPPER = (rs, row) -> {
        ProjectContainer entity = new ProjectContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public ProjectContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectContainer> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectContainer> findByCreatedBy(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByPerilCode(String perilCode) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectContainer> findByQuantity(int quantity) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectContainer> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByProjectRef(String projectRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectContainer> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ProjectContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ProjectContainer> findByPerilCode2(String perilCode) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectContainer> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectContainer> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectContainer> findByPerilCode3(String perilCode) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectContainer> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectContainer> findByRemarks(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectContainer> findByRemarks2(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByPerilCode4(String perilCode) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectContainer> findByProjectRef2(String projectRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectContainer> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectContainer> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectContainer> findByRemarks3(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByRemarks4(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectContainer> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectContainer> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectContainer> findByRemarks5(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByContainerNo3(String containerNo) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ProjectContainer> findByContainerNo4(String containerNo) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ProjectContainer> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectContainer> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByPerilCode5(String perilCode) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectContainer> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectContainer> findByQuantity2(int quantity) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectContainer> findByCreatedBy7(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByPerilCode6(String perilCode) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectContainer> findByRemarks6(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByRemarks7(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByContainerNo5(String containerNo) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ProjectContainer> findByRemarks8(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectContainer> findByQuantity3(int quantity) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectContainer> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectContainer> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findByRemarks9(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectContainer> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectContainer> findByContainerNo6(String containerNo) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ProjectContainer> findByCreatedBy8(String createdBy) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectContainer> findByRemarks10(String remarks) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectContainer> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectContainer> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectContainer> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectContainer> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectContainer> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, PROJECT_REF, QUANTITY, RESERVE_AMOUNT, PERIL_CODE FROM QNM.PROJECT_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
