/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullQuoteRepository - generated from the policy administration domain model; maintained by hand since 1995-09-13.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens hull quote ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2023-09-02
 */
@Repository
public class HullQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullQuote> MAPPER = (rs, row) -> {
        HullQuote entity = new HullQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public HullQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullQuote> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullQuote> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullQuote> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullQuote> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullQuote> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullQuote> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullQuote> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullQuote> findByVoyageRef(String voyageRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullQuote> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByStatusCode(String statusCode) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullQuote> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullQuote> findByTreatyRef(String treatyRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullQuote> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullQuote> findByVesselName(String vesselName) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullQuote> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullQuote> findByStatusCode2(String statusCode) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullQuote> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullQuote> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullQuote> findByStatusCode3(String statusCode) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullQuote> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullQuote> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullQuote> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullQuote> findByQuoteNo4(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullQuote> findByQuoteNo5(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByVesselName2(String vesselName) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullQuote> findByStatusCode4(String statusCode) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullQuote> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullQuote> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullQuote> findByHullRef(String hullRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullQuote> findByQuoteNo6(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullQuote> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullQuote> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullQuote> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullQuote> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullQuote> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullQuote> findByHullRef2(String hullRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullQuote> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullQuote> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullQuote> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullQuote> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullQuote> findByQuoteNo7(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullQuote> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullQuote> findByQuoteNo8(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<HullQuote> findByQuoteNo9(String quoteNo) {
        String sql = "SELECT QUOTE_NO, HULL_REF, CANCELLED_FLAG, VOYAGE_REF, PORT_OF_DISCHARGE FROM QNM.HULL_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

}
