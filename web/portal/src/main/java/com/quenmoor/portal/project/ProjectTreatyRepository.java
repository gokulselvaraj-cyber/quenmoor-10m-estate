/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectTreatyRepository - generated from the policy administration domain model; maintained by hand since 2000-09-26.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles project treaty for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2024-09-24
 */
@Repository
public class ProjectTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectTreaty> MAPPER = (rs, row) -> {
        ProjectTreaty entity = new ProjectTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public ProjectTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectTreaty> findByRemarks(String remarks) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectTreaty> findByCountryCode(String countryCode) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectTreaty> findByContainerCount(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByVesselName(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByQuantity(int quantity) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectTreaty> findByContainerCount2(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByCountryCode2(String countryCode) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectTreaty> findByRemarks2(String remarks) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectTreaty> findByQuantity2(int quantity) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectTreaty> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectTreaty> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByContainerCount3(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectTreaty> findByRemarks3(String remarks) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectTreaty> findByContainerCount4(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByVesselName2(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByQuantity3(int quantity) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectTreaty> findByContainerCount5(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByQuantity4(int quantity) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectTreaty> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<ProjectTreaty> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByTreatyNo2(String treatyNo) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<ProjectTreaty> findByTreatyNo3(String treatyNo) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<ProjectTreaty> findByProjectRef(String projectRef) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectTreaty> findByContainerCount6(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByVesselName3(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByProjectRef2(String projectRef) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectTreaty> findByTreatyNo4(String treatyNo) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<ProjectTreaty> findByCountryCode3(String countryCode) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectTreaty> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByVesselName4(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByQuantity5(int quantity) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectTreaty> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByVesselName5(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByVesselName6(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByQuantity6(int quantity) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectTreaty> findByContainerCount7(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByProjectRef3(String projectRef) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectTreaty> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectTreaty> findByVesselName7(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectTreaty> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByContainerCount8(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByProjectRef4(String projectRef) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectTreaty> findByContainerCount9(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByRemarks4(String remarks) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectTreaty> findByCountryCode4(String countryCode) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectTreaty> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByContainerCount10(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByTreatyNo5(String treatyNo) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<ProjectTreaty> findByProjectRef5(String projectRef) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectTreaty> findByRemarks5(String remarks) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectTreaty> findByCountryCode5(String countryCode) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectTreaty> findByCountryCode6(String countryCode) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectTreaty> findByTreatyNo6(String treatyNo) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<ProjectTreaty> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectTreaty> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectTreaty> findByContainerCount11(int containerCount) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectTreaty> findByVesselName8(String vesselName) {
        String sql = "SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM QNM.PROJECT_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
