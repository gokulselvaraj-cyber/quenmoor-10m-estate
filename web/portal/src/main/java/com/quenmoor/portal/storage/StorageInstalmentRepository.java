/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2019-12-04.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses storage instalment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2018-12-04
 */
@Repository
public class StorageInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageInstalment> MAPPER = (rs, row) -> {
        StorageInstalment entity = new StorageInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public StorageInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageInstalment> findByRemarks(String remarks) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageInstalment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageInstalment> findByCountryCode(String countryCode) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageInstalment> findByInsuredName(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<StorageInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<StorageInstalment> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageInstalment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<StorageInstalment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<StorageInstalment> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageInstalment> findByInsuredName2(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageInstalment> findByStorageRef(String storageRef) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageInstalment> findByInsuredName3(String insuredName) {
        String sql = "SELECT INSTALMENT_NO, STORAGE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, INSURED_NAME FROM QNM.STORAGE_INSTALMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
