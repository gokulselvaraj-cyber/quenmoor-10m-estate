/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandDocumentRepository - generated from the policy administration domain model; maintained by hand since 1996-12-28.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches inland document for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2018-09-27
 */
@Repository
public class InlandDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandDocument> MAPPER = (rs, row) -> {
        InlandDocument entity = new InlandDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public InlandDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandDocument> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByPriority(int priority) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandDocument> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandDocument> findByInlandRef(String inlandRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandDocument> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findByVoyageRef(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandDocument> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandDocument> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandDocument> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandDocument> findByVesselName(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<InlandDocument> findByPriority2(int priority) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandDocument> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findByInlandRef2(String inlandRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandDocument> findByPriority3(int priority) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandDocument> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandDocument> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandDocument> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandDocument> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandDocument> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByInlandRef3(String inlandRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandDocument> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByVesselName2(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandDocument> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandDocument> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findByInlandRef4(String inlandRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandDocument> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandDocument> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandDocument> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findByPriority4(int priority) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandDocument> findByInlandRef5(String inlandRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandDocument> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandDocument> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandDocument> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandDocument> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<InlandDocument> findByVesselName3(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandDocument> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandDocument> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandDocument> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandDocument> findByPriority5(int priority) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandDocument> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandDocument> findByVesselName4(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandDocument> findByVesselName5(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandDocument> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandDocument> findByUpdatedTs11(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, LIEN_FLAG FROM QNM.INLAND_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
