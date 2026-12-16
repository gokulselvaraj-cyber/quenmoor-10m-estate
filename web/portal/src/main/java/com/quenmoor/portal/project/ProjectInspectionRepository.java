/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInspectionRepository - generated from the policy administration domain model; maintained by hand since 1994-12-06.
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
 * Component that allocates project inspection before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1997-02-06
 */
@Repository
public class ProjectInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectInspection> MAPPER = (rs, row) -> {
        ProjectInspection entity = new ProjectInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public ProjectInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectInspection> findByPriority(int priority) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectInspection> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectInspection> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByPriority2(int priority) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectInspection> findByCountryCode(String countryCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectInspection> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByCountryCode2(String countryCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectInspection> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectInspection> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectInspection> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findByPriority3(int priority) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectInspection> findByProjectRef(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectInspection> findByProjectRef2(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByCountryCode3(String countryCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectInspection> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectInspection> findByStatusCode(String statusCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectInspection> findByInspectionNo4(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByInspectionNo5(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInspection> findByProjectRef3(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByProjectRef4(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByProjectRef5(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInspection> findByProjectRef6(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectInspection> findByInspectionNo6(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByProjectRef7(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectInspection> findByInspectionNo7(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByPriority4(int priority) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectInspection> findByInspectionNo8(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectInspection> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectInspection> findByCountryCode4(String countryCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectInspection> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByProjectRef8(String projectRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInspection> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectInspection> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInspection> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectInspection> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectInspection> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByInspectionNo9(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByCountryCode5(String countryCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectInspection> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectInspection> findByInspectionNo10(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ProjectInspection> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectInspection> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectInspection> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInspection> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInspection> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectInspection> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectInspection> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM QNM.PROJECT_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
