/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitDepotRepository - generated from the policy administration domain model; maintained by hand since 2018-03-08.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates transit depot once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2002-04-13
 */
@Repository
public class TransitDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitDepot> MAPPER = (rs, row) -> {
        TransitDepot entity = new TransitDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public TransitDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitDepot> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDepot> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<TransitDepot> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitDepot> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitDepot> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitDepot> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitDepot> findByTransitRef(String transitRef) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDepot> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitDepot> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDepot> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitDepot> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitDepot> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDepot> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitDepot> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitDepot> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitDepot> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByTransitRef2(String transitRef) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDepot> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitDepot> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitDepot> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitDepot> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitDepot> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitDepot> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitDepot> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByTransitRef3(String transitRef) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitDepot> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitDepot> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, TRANSIT_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, LINE_COUNT FROM QNM.TRANSIT_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
