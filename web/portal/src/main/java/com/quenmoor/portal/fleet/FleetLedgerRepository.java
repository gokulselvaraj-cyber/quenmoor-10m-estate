/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLedgerRepository - generated from the policy administration domain model; maintained by hand since 2004-03-15.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches fleet ledger for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2016-06-17
 */
@Repository
public class FleetLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetLedger> MAPPER = (rs, row) -> {
        FleetLedger entity = new FleetLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public FleetLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetLedger> findByVesselName(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByVesselName2(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLedger> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByVesselName3(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetLedger> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLedger> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetLedger> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLedger> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLedger> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLedger> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetLedger> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetLedger> findByLedgerNo3(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByVesselName4(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetLedger> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetLedger> findByLedgerNo4(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByLedgerNo5(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByVesselName5(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLedger> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetLedger> findByVesselName6(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByLedgerNo6(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLedger> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetLedger> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetLedger> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetLedger> findByVesselName7(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetLedger> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLedger> findByFleetRef(String fleetRef) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLedger> findByVesselName8(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLedger> findByLedgerNo7(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<FleetLedger> findByVesselName9(String vesselName) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLedger> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM QNM.FLEET_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
