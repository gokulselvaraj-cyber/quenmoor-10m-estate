/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2005-09-05.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives inland accumulation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1995-03-07
 */
@Repository
public class InlandAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandAccumulation> MAPPER = (rs, row) -> {
        InlandAccumulation entity = new InlandAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public InlandAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandAccumulation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAccumulation> findByLineCount(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandAccumulation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandAccumulation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandAccumulation> findByVesselName(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandAccumulation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandAccumulation> findByLineCount2(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandAccumulation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAccumulation> findByInlandRef(String inlandRef) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAccumulation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandAccumulation> findByInlandRef2(String inlandRef) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAccumulation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAccumulation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAccumulation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAccumulation> findByLineCount3(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<InlandAccumulation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandAccumulation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<InlandAccumulation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<InlandAccumulation> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAccumulation> findByVesselName2(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandAccumulation> findByVesselName3(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandAccumulation> findByVesselName4(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandAccumulation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAccumulation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAccumulation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandAccumulation> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandAccumulation> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAccumulation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandAccumulation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT ACCUMULATION_NO, INLAND_REF, VOYAGE_REF, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.INLAND_ACCUMULATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
