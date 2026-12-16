/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReserveRepository - generated from the policy administration domain model; maintained by hand since 2015-06-21.
 */
package com.quenmoor.portal.transit;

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
 * Component that validates transit reserve for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1994-08-20
 */
@Repository
public class TransitReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitReserve> MAPPER = (rs, row) -> {
        TransitReserve entity = new TransitReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public TransitReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitReserve> findByPerilCode(String perilCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitReserve> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitReserve> findByPerilCode2(String perilCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitReserve> findByTransitRef(String transitRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReserve> findByCountryCode(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByContainerCount(int containerCount) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitReserve> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReserve> findByCountryCode2(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findByCountryCode3(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReserve> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReserve> findByCountryCode4(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findByContainerCount2(int containerCount) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitReserve> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitReserve> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReserve> findByContainerCount3(int containerCount) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitReserve> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReserve> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReserve> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitReserve> findByTransitRef2(String transitRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReserve> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitReserve> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitReserve> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitReserve> findByContainerCount4(int containerCount) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByReserveNo5(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByContainerCount5(int containerCount) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitReserve> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByTransitRef3(String transitRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReserve> findByContainerCount6(int containerCount) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitReserve> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitReserve> findByTransitRef4(String transitRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReserve> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findByCountryCode5(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findByReserveNo6(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitReserve> findByReserveNo7(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitReserve> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitReserve> findByCountryCode6(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findByPerilCode3(String perilCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitReserve> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitReserve> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findByReserveNo8(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<TransitReserve> findByPerilCode4(String perilCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitReserve> findByCountryCode7(String countryCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitReserve> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findByPerilCode5(String perilCode) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitReserve> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitReserve> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitReserve> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitReserve> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitReserve> findByReserveNo9(String reserveNo) {
        String sql = "SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM QNM.TRANSIT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

}
