/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRouteRepository - generated from the policy administration domain model; maintained by hand since 2010-12-10.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives marine route for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2014-12-03
 */
@Repository
public class MarineRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineRoute> MAPPER = (rs, row) -> {
        MarineRoute entity = new MarineRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public MarineRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineRoute> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRoute> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRoute> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRoute> findByMarineRef(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByMarineRef2(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByMarineRef3(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<MarineRoute> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineRoute> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findByMarineRef4(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<MarineRoute> findByCreatedBy(String createdBy) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRoute> findByPerilCode(String perilCode) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineRoute> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<MarineRoute> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRoute> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRoute> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineRoute> findByPerilCode2(String perilCode) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineRoute> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findByPerilCode3(String perilCode) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineRoute> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRoute> findByMarineRef5(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findByMarineRef6(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRoute> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRoute> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findByPerilCode4(String perilCode) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineRoute> findByMarineRef7(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRoute> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRoute> findByMarineRef8(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findByMarineRef9(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<MarineRoute> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRoute> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineRoute> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineRoute> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<MarineRoute> findByMarineRef10(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRoute> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRoute> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRoute> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRoute> findByMarineRef11(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRoute> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineRoute> findByPerilCode5(String perilCode) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineRoute> findByMarineRef12(String marineRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRoute> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineRoute> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRoute> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRoute> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineRoute> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.MARINE_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
