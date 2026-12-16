/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLineslipRepository - generated from the policy administration domain model; maintained by hand since 2013-08-16.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts fleet lineslip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2003-04-22
 */
@Repository
public class FleetLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetLineslip> MAPPER = (rs, row) -> {
        FleetLineslip entity = new FleetLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public FleetLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<FleetLineslip> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLineslip> findByFleetRef(String fleetRef) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLineslip> findByQuantity(int quantity) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLineslip> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLineslip> findByStatusCode(String statusCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetLineslip> findByCountryCode(String countryCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLineslip> findByFleetRef2(String fleetRef) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLineslip> findByContactEmail(String contactEmail) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetLineslip> findByCountryCode2(String countryCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLineslip> findByQuantity2(int quantity) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLineslip> findByQuantity3(int quantity) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLineslip> findByVesselName(String vesselName) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLineslip> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLineslip> findByQuantity4(int quantity) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<FleetLineslip> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetLineslip> findByCreatedBy(String createdBy) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<FleetLineslip> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetLineslip> findByCountryCode3(String countryCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLineslip> findByLineslipNo4(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<FleetLineslip> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetLineslip> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLineslip> findByContactEmail2(String contactEmail) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetLineslip> findByCountryCode4(String countryCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLineslip> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetLineslip> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetLineslip> findByStatusCode2(String statusCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetLineslip> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLineslip> findByVesselName2(String vesselName) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLineslip> findByCountryCode5(String countryCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLineslip> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetLineslip> findByCreatedBy2(String createdBy) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetLineslip> findByQuantity5(int quantity) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLineslip> findByVesselName3(String vesselName) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLineslip> findByQuantity6(int quantity) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLineslip> findByStatusCode3(String statusCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetLineslip> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetLineslip> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetLineslip> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetLineslip> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLineslip> findByStatusCode4(String statusCode) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetLineslip> findByLineslipNo5(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<FleetLineslip> findByFleetRef3(String fleetRef) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLineslip> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetLineslip> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, FLEET_REF, VOYAGE_REF, VESSEL_NAME, UPDATED_TS FROM QNM.FLEET_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
