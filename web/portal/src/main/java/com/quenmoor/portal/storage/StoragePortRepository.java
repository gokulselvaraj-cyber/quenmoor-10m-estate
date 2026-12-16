/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePortRepository - generated from the policy administration domain model; maintained by hand since 1994-12-07.
 */
package com.quenmoor.portal.storage;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads storage port for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-12-25
 */
@Repository
public class StoragePortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StoragePort> MAPPER = (rs, row) -> {
        StoragePort entity = new StoragePort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public StoragePortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StoragePort> findByCargoClass(String cargoClass) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StoragePort> findByQuantity(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByQuantity2(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByQuantity3(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByCreatedBy(String createdBy) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StoragePort> findByStorageRef(String storageRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePort> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePort> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StoragePort> findByStorageRef2(String storageRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePort> findByQuantity4(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePort> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StoragePort> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StoragePort> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePort> findByQuantity5(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByCountryCode(String countryCode) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StoragePort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<StoragePort> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePort> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StoragePort> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePort> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StoragePort> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePort> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StoragePort> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePort> findByContactEmail(String contactEmail) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePort> findByQuantity6(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePort> findByCountryCode2(String countryCode) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StoragePort> findByInsuredName2(String insuredName) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePort> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StoragePort> findByStorageRef3(String storageRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePort> findByQuantity7(int quantity) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePort> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StoragePort> findByInsuredName3(String insuredName) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePort> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePort> findByStorageRef4(String storageRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePort> findByCreatedBy4(String createdBy) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StoragePort> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePort> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePort> findByContactEmail4(String contactEmail) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StoragePort> findByInsuredName4(String insuredName) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StoragePort> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT PORT_NO, STORAGE_REF, COUNTRY_CODE, UPDATED_TS, CREATED_BY FROM QNM.STORAGE_PORT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
