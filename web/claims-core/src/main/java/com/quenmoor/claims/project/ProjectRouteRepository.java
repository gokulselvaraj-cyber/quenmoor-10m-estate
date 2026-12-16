/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRouteRepository - generated from the policy administration domain model; maintained by hand since 2015-07-02.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles project route for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2018-09-27
 */
@Repository
public class ProjectRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectRoute> MAPPER = (rs, row) -> {
        ProjectRoute entity = new ProjectRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public ProjectRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectRoute> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByRemarks(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectRoute> findByContainerCount(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectRoute> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ProjectRoute> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByRemarks2(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByRemarks3(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByContainerCount2(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByRemarks4(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByRemarks5(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByProjectRef(String projectRef) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRoute> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByProjectRef2(String projectRef) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRoute> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectRoute> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByContainerCount3(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ProjectRoute> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ProjectRoute> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByContainerCount4(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByRemarks6(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ProjectRoute> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRoute> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectRoute> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByContainerCount5(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByProjectRef3(String projectRef) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRoute> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectRoute> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByContainerCount6(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRoute> findByContainerCount7(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByRemarks7(String remarks) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ProjectRoute> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByPortOfDischarge9(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByProjectRef4(String projectRef) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRoute> findByPortOfDischarge10(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByContainerCount8(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRoute> findByPortOfDischarge11(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRoute> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByContainerCount9(int containerCount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRoute> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectRoute> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectRoute> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM QNM.PROJECT_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
