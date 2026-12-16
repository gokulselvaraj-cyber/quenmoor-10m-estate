/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2021-07-04.
 */
package com.quenmoor.portal.hull;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates hull accumulation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2003-05-07
 */
@Repository
public class HullAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullAccumulation> MAPPER = (rs, row) -> {
        HullAccumulation entity = new HullAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public HullAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<HullAccumulation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullAccumulation> findByContactEmail(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<HullAccumulation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullAccumulation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullAccumulation> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullAccumulation> findByRemarks(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullAccumulation> findByHullRef(String hullRef) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAccumulation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullAccumulation> findByRemarks2(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullAccumulation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullAccumulation> findByVesselName(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<HullAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<HullAccumulation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullAccumulation> findByVesselName2(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAccumulation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullAccumulation> findByRemarks3(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullAccumulation> findByRemarks4(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullAccumulation> findByContactEmail4(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullAccumulation> findByAccumulationNo5(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<HullAccumulation> findByVesselName3(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAccumulation> findByVesselName4(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAccumulation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullAccumulation> findByHullRef2(String hullRef) {
        String sql = "SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM QNM.HULL_ACCUMULATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

}
