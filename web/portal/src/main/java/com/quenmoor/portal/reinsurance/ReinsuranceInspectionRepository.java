/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceInspectionRepository - generated from the policy administration domain model; maintained by hand since 2010-06-01.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that reports on reinsurance inspection so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2003-01-02
 */
@Repository
public class ReinsuranceInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceInspection> MAPPER = (rs, row) -> {
        ReinsuranceInspection entity = new ReinsuranceInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public ReinsuranceInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceInspection> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceInspection> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceInspection> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInspection> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceInspection> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInspection> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceInspection> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInspection> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceInspection> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInspection> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceInspection> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInspection> findByStatusCode(String statusCode) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInspection> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceInspection> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceInspection> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceInspection> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInspection> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInspection> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInspection> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInspection> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInspection> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceInspection> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInspection> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInspection> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceInspection> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInspection> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceInspection> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceInspection> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ReinsuranceInspection> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInspection> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceInspection> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceInspection> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceInspection> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceInspection> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceInspection> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceInspection> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceInspection> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceInspection> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInspection> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceInspection> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceInspection> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInspection> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInspection> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInspection> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceInspection> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInspection> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceInspection> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<ReinsuranceInspection> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceInspection> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInspection> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInspection> findByCreatedBy4(String createdBy) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInspection> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, REINSURANCE_REF, STATUS_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.REINSURANCE_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
