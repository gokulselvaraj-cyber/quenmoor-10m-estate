/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectCancellationRepository - generated from the policy administration domain model; maintained by hand since 2004-03-11.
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
 * Component that validates project cancellation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1999-08-08
 */
@Repository
public class ProjectCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectCancellation> MAPPER = (rs, row) -> {
        ProjectCancellation entity = new ProjectCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public ProjectCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectCancellation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByRemarks(String remarks) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByRemarks2(String remarks) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCancellation> findByCargoClass(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCancellation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCancellation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCancellation> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectCancellation> findByQuantity(int quantity) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCancellation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectCancellation> findByQuantity2(int quantity) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCancellation> findByQuantity3(int quantity) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCancellation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCancellation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCancellation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectCancellation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCancellation> findByCountryCode(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCancellation> findByQuantity4(int quantity) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCancellation> findByCountryCode2(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCancellation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectCancellation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCancellation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectCancellation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByRemarks3(String remarks) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCancellation> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCancellation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCancellation> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCancellation> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCancellation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectCancellation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectCancellation> findByCancellationNo5(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByProjectRef(String projectRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCancellation> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCancellation> findByQuantity5(int quantity) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCancellation> findByProjectRef2(String projectRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCancellation> findByProjectRef3(String projectRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCancellation> findByRemarks4(String remarks) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectCancellation> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCancellation> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCancellation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectCancellation> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectCancellation> findByCancellationNo6(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByCancellationNo7(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ProjectCancellation> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, PROJECT_REF, TREATY_REF, VOYAGE_REF, PORT_OF_LOADING FROM QNM.PROJECT_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
