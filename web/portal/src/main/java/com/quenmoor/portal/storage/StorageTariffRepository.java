/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageTariffRepository - generated from the policy administration domain model; maintained by hand since 2021-03-16.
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
 * Component that allocates storage tariff so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2018-04-03
 */
@Repository
public class StorageTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageTariff> MAPPER = (rs, row) -> {
        StorageTariff entity = new StorageTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public StorageTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageTariff> findByCargoClass(String cargoClass) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageTariff> findByRemarks(String remarks) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageTariff> findByStorageRef(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageTariff> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageTariff> findByStorageRef2(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<StorageTariff> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageTariff> findByRemarks2(String remarks) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageTariff> findByVoyageRef(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageTariff> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageTariff> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageTariff> findByStorageRef3(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageTariff> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageTariff> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByStorageRef4(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<StorageTariff> findByStorageRef5(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findByStorageRef6(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByTariffNo3(String tariffNo) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<StorageTariff> findByStorageRef7(String storageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageTariff> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageTariff> findByRemarks3(String remarks) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageTariff> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageTariff> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageTariff> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.STORAGE_TARIFF WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
