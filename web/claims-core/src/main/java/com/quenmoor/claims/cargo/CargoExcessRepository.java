/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoExcessRepository - generated from the policy administration domain model; maintained by hand since 1997-11-02.
 */
package com.quenmoor.claims.cargo;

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
 * Component that loads cargo excess for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2017-03-05
 */
@Repository
public class CargoExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoExcess> MAPPER = (rs, row) -> {
        CargoExcess entity = new CargoExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public CargoExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoExcess> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExcess> findByVesselName(String vesselName) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoExcess> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoExcess> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoExcess> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoExcess> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoExcess> findByVesselName2(String vesselName) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoExcess> findByVesselName3(String vesselName) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoExcess> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExcess> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExcess> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoExcess> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExcess> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoExcess> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoExcess> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoExcess> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoExcess> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExcess> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoExcess> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoExcess> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findByVesselName4(String vesselName) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoExcess> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoExcess> findByCargoRef(String cargoRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoExcess> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExcess> findByExcessNo5(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findByExcessNo6(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findByCargoRef2(String cargoRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoExcess> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExcess> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoExcess> findByExcessNo7(String excessNo) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<CargoExcess> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoExcess> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByVesselName5(String vesselName) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoExcess> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoExcess> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExcess> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoExcess> findByVesselName6(String vesselName) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoExcess> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoExcess> findByUpdatedTs11(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoExcess> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, CARGO_REF, UPDATED_TS, BROKER_REF, SETTLEMENT_DATE FROM QNM.CARGO_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
