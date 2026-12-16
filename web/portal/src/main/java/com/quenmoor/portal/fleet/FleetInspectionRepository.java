/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInspectionRepository - generated from the policy administration domain model; maintained by hand since 2012-08-25.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches fleet inspection for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2015-11-09
 */
@Repository
public class FleetInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetInspection> MAPPER = (rs, row) -> {
        FleetInspection entity = new FleetInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public FleetInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetInspection> findByPerilCode(String perilCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetInspection> findByFleetRef(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetInspection> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetInspection> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInspection> findByPerilCode2(String perilCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetInspection> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetInspection> findByPerilCode3(String perilCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<FleetInspection> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetInspection> findByStatusCode(String statusCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetInspection> findByContainerCount(int containerCount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInspection> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInspection> findByFleetRef2(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetInspection> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetInspection> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInspection> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInspection> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetInspection> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetInspection> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetInspection> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetInspection> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetInspection> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetInspection> findByFleetRef3(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetInspection> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInspection> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<FleetInspection> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetInspection> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetInspection> findByFleetRef4(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetInspection> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetInspection> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetInspection> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetInspection> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInspection> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetInspection> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetInspection> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetInspection> findByPerilCode4(String perilCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetInspection> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetInspection> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetInspection> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetInspection> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<FleetInspection> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInspection> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetInspection> findByInspectionNo4(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<FleetInspection> findByFleetRef5(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByContainerCount5(int containerCount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInspection> findByStatusCode5(String statusCode) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetInspection> findByInspectionNo5(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<FleetInspection> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInspection> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetInspection> findByFleetRef6(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetInspection> findByFleetRef7(String fleetRef) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInspection> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetInspection> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findByContactEmail4(String contactEmail) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetInspection> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInspection> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM QNM.FLEET_INSPECTION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
