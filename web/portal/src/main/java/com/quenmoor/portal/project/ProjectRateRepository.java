/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRateRepository - generated from the policy administration domain model; maintained by hand since 1999-04-16.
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
 * Component that archives project rate once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2020-01-16
 */
@Repository
public class ProjectRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectRate> MAPPER = (rs, row) -> {
        ProjectRate entity = new ProjectRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public ProjectRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByProjectRef(String projectRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRate> findByPerilCode(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByCreatedBy(String createdBy) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectRate> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectRate> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByPerilCode2(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByPerilCode3(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByStatusCode(String statusCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectRate> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByPerilCode4(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectRate> findByStatusCode2(String statusCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectRate> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectRate> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectRate> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectRate> findByPerilCode5(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByRateNo5(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByStatusCode3(String statusCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectRate> findByStatusCode4(String statusCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectRate> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectRate> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectRate> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectRate> findByPerilCode6(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByProjectRef2(String projectRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRate> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectRate> findByRateNo6(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRate> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByPortOfLoading10(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByPerilCode7(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByRateNo7(String rateNo) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<ProjectRate> findByPerilCode8(String perilCode) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRate> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRate> findByProjectRef3(String projectRef) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRate> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectRate> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectRate> findByPortOfLoading11(String portOfLoading) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRate> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, PROJECT_REF, PORT_OF_LOADING, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.PROJECT_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
