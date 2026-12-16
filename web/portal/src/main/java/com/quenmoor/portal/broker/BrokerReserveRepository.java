/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerReserveRepository - generated from the policy administration domain model; maintained by hand since 2007-05-28.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates broker reserve ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2023-05-02
 */
@Repository
public class BrokerReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerReserve> MAPPER = (rs, row) -> {
        BrokerReserve entity = new BrokerReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public BrokerReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerReserve> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerReserve> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReserve> findByVesselName(String vesselName) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerReserve> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReserve> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReserve> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReserve> findByVesselName2(String vesselName) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerReserve> findByPerilCode(String perilCode) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<BrokerReserve> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReserve> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReserve> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<BrokerReserve> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReserve> findByQuantity(int quantity) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerReserve> findByPerilCode2(String perilCode) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerReserve> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReserve> findByQuantity2(int quantity) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<BrokerReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<BrokerReserve> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReserve> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerReserve> findByVesselName3(String vesselName) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerReserve> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReserve> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerReserve> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReserve> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerReserve> findByContactEmail(String contactEmail) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerReserve> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerReserve> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerReserve> findByReserveNo5(String reserveNo) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<BrokerReserve> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReserve> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerReserve> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerReserve> findByReserveNo6(String reserveNo) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<BrokerReserve> findByVesselName4(String vesselName) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerReserve> findByPerilCode3(String perilCode) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerReserve> findByPerilCode4(String perilCode) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerReserve> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerReserve> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReserve> findByVesselName5(String vesselName) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerReserve> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM QNM.BROKER_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
