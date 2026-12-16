/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCarrierRepository - generated from the policy administration domain model; maintained by hand since 2006-04-14.
 */
package com.quenmoor.portal.offshore;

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
 * Component that archives offshore carrier once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2007-05-25
 */
@Repository
public class OffshoreCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCarrier> MAPPER = (rs, row) -> {
        OffshoreCarrier entity = new OffshoreCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public OffshoreCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCarrier> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCarrier> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByInsuredName2(String insuredName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCarrier> findByCargoClass(String cargoClass) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreCarrier> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCarrier> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreCarrier> findByVesselName(String vesselName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<OffshoreCarrier> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCarrier> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCarrier> findByVesselName2(String vesselName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCarrier> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreCarrier> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCarrier> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByPerilCode(String perilCode) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreCarrier> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByVesselName3(String vesselName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCarrier> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCarrier> findByPerilCode2(String perilCode) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreCarrier> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCarrier> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCarrier> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCarrier> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCarrier> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCarrier> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCarrier> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCarrier> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCarrier> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCarrier> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<OffshoreCarrier> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCarrier> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCarrier> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCarrier> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByCarrierNo3(String carrierNo) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<OffshoreCarrier> findByPerilCode3(String perilCode) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreCarrier> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreCarrier> findByVesselName4(String vesselName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCarrier> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCarrier> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCarrier> findByOffshoreRef6(String offshoreRef) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCarrier> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreCarrier> findByInsuredName3(String insuredName) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCarrier> findByPerilCode4(String perilCode) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreCarrier> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, OFFSHORE_REF, NET_AMOUNT, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.OFFSHORE_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
