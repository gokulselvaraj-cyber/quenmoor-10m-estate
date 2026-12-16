/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSalvageRepository - generated from the policy administration domain model; maintained by hand since 2017-09-12.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates fleet salvage after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2015-01-03
 */
@Repository
public class FleetSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetSalvage> MAPPER = (rs, row) -> {
        FleetSalvage entity = new FleetSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public FleetSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetSalvage> findByFleetRef(String fleetRef) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSalvage> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetSalvage> findByStatusCode(String statusCode) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetSalvage> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetSalvage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSalvage> findByCargoClass(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetSalvage> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSalvage> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetSalvage> findByPerilCode(String perilCode) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<FleetSalvage> findByStatusCode2(String statusCode) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<FleetSalvage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSalvage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetSalvage> findByStatusCode3(String statusCode) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetSalvage> findByInsuredName(String insuredName) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetSalvage> findByInsuredName2(String insuredName) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetSalvage> findByPerilCode2(String perilCode) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<FleetSalvage> findByFleetRef2(String fleetRef) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSalvage> findByInsuredName3(String insuredName) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetSalvage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSalvage> findByStatusCode4(String statusCode) {
        String sql = "SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM QNM.FLEET_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
