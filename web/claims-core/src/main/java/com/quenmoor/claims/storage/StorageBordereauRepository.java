/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageBordereauRepository - generated from the policy administration domain model; maintained by hand since 2004-02-27.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves storage bordereau once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1999-07-01
 */
@Repository
public class StorageBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageBordereau> MAPPER = (rs, row) -> {
        StorageBordereau entity = new StorageBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public StorageBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageBordereau> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBordereau> findByRemarks(String remarks) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageBordereau> findByLineCount(int lineCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBordereau> findByInsuredName(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageBordereau> findByInsuredName2(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageBordereau> findByVoyageRef(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageBordereau> findByBordereauNo(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<StorageBordereau> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageBordereau> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageBordereau> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageBordereau> findByLineCount2(int lineCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBordereau> findByInsuredName3(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageBordereau> findByContainerCount(int containerCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageBordereau> findByStorageRef(String storageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBordereau> findByInsuredName4(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageBordereau> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageBordereau> findByStorageRef2(String storageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBordereau> findByContainerCount2(int containerCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageBordereau> findByBordereauNo2(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<StorageBordereau> findByRemarks2(String remarks) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageBordereau> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageBordereau> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageBordereau> findByVesselName(String vesselName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageBordereau> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBordereau> findByStorageRef3(String storageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBordereau> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageBordereau> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageBordereau> findByInsuredName5(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageBordereau> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageBordereau> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageBordereau> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageBordereau> findByLineCount3(int lineCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBordereau> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageBordereau> findByContainerCount3(int containerCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageBordereau> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBordereau> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageBordereau> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageBordereau> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBordereau> findByLineCount4(int lineCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBordereau> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBordereau> findByVesselName2(String vesselName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageBordereau> findByVesselName3(String vesselName) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageBordereau> findByStorageRef4(String storageRef) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBordereau> findByLineCount5(int lineCount) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBordereau> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT BORDEREAU_NO, STORAGE_REF, VESSEL_NAME, LINE_COUNT, PORT_OF_DISCHARGE FROM QNM.STORAGE_BORDEREAU WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
