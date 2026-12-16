/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageAdjusterRepository - generated from the policy administration domain model; maintained by hand since 2008-06-15.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens storage adjuster once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2017-01-22
 */
@Repository
public class StorageAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageAdjuster> MAPPER = (rs, row) -> {
        StorageAdjuster entity = new StorageAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public StorageAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageAdjuster> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageAdjuster> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageAdjuster> findByCargoClass(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageAdjuster> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageAdjuster> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageAdjuster> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageAdjuster> findByStorageRef(String storageRef) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageAdjuster> findByStatusCode(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageAdjuster> findByRemarks(String remarks) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageAdjuster> findByVesselName(String vesselName) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageAdjuster> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<StorageAdjuster> findByVesselName2(String vesselName) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageAdjuster> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageAdjuster> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAdjuster> findByRemarks2(String remarks) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageAdjuster> findByStatusCode2(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageAdjuster> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageAdjuster> findByStatusCode3(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageAdjuster> findByStatusCode4(String statusCode) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageAdjuster> findByStorageRef2(String storageRef) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageAdjuster> findByVesselName3(String vesselName) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageAdjuster> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageAdjuster> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageAdjuster> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageAdjuster> findByVesselName4(String vesselName) {
        String sql = "SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM QNM.STORAGE_ADJUSTER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
