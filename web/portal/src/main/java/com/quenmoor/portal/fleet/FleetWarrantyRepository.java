/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetWarrantyRepository - generated from the policy administration domain model; maintained by hand since 1997-09-24.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates fleet warranty once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2016-10-25
 */
@Repository
public class FleetWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetWarranty> MAPPER = (rs, row) -> {
        FleetWarranty entity = new FleetWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public FleetWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetWarranty> findByFleetRef(String fleetRef) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetWarranty> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetWarranty> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetWarranty> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetWarranty> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetWarranty> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<FleetWarranty> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetWarranty> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetWarranty> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<FleetWarranty> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT WARRANTY_NO, FLEET_REF, VOYAGE_REF, SURVEYOR_REF, PORT_OF_LOADING FROM QNM.FLEET_WARRANTY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
