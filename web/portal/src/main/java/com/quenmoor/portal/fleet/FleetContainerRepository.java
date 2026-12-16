/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetContainerRepository - generated from the policy administration domain model; maintained by hand since 1995-09-09.
 */
package com.quenmoor.portal.fleet;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts fleet container when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2009-01-08
 */
@Repository
public class FleetContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetContainer> MAPPER = (rs, row) -> {
        FleetContainer entity = new FleetContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public FleetContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetContainer> findByFleetRef(String fleetRef) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetContainer> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetContainer> findByCargoClass(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetContainer> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetContainer> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetContainer> findByPerilCode(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByContainerCount(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByContainerCount2(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetContainer> findByPerilCode2(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByVesselName(String vesselName) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetContainer> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetContainer> findByContainerNo3(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetContainer> findByPerilCode3(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetContainer> findByVesselName2(String vesselName) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetContainer> findByVesselName3(String vesselName) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetContainer> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetContainer> findByContainerCount3(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetContainer> findByVesselName4(String vesselName) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetContainer> findByPerilCode4(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByContainerCount4(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByContainerNo4(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByFleetRef3(String fleetRef) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetContainer> findByPerilCode5(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByContainerNo5(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetContainer> findByContainerCount5(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByContainerNo6(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByContainerNo7(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByContainerNo8(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<FleetContainer> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetContainer> findByCountryCode(String countryCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetContainer> findByPerilCode6(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetContainer> findByCountryCode2(String countryCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetContainer> findByContainerCount6(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByPerilCode7(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetContainer> findByPerilCode8(String perilCode) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetContainer> findByVesselName5(String vesselName) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetContainer> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetContainer> findByContainerCount7(int containerCount) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetContainer> findByVesselName6(String vesselName) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetContainer> findByContainerNo9(String containerNo) {
        String sql = "SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM QNM.FLEET_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

}
