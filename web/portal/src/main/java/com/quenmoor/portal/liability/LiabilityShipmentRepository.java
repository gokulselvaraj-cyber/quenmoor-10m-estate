/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityShipmentRepository - generated from the policy administration domain model; maintained by hand since 2012-04-07.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads liability shipment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2000-05-15
 */
@Repository
public class LiabilityShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityShipment> MAPPER = (rs, row) -> {
        LiabilityShipment entity = new LiabilityShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public LiabilityShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityShipment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityShipment> findByCargoClass(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityShipment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityShipment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityShipment> findByQuantity(int quantity) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityShipment> findByVesselName(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityShipment> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityShipment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityShipment> findByQuantity2(int quantity) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityShipment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityShipment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityShipment> findByVesselName2(String vesselName) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityShipment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityShipment> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityShipment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<LiabilityShipment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityShipment> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityShipment> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SHIPMENT_NO, LIABILITY_REF, QUANTITY, EXPIRY_DATE, VOYAGE_REF FROM QNM.LIABILITY_SHIPMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
