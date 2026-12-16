/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCertificateRepository - generated from the policy administration domain model; maintained by hand since 1994-04-01.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates cargo certificate ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2018-10-10
 */
@Repository
public class CargoCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCertificate> MAPPER = (rs, row) -> {
        CargoCertificate entity = new CargoCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public CargoCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCertificate> findByCargoRef(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCertificate> findByCreatedBy(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCertificate> findByContainerCount(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCertificate> findByContainerCount2(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<CargoCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<CargoCertificate> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoCertificate> findByCertificateNo3(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<CargoCertificate> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCertificate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCertificate> findByLineCount(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoCertificate> findByCargoClass(String cargoClass) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoCertificate> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCertificate> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByLineCount2(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoCertificate> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCertificate> findByCargoRef3(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCertificate> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCertificate> findByCargoRef4(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCertificate> findByCertificateNo4(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<CargoCertificate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoCertificate> findByLineCount3(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoCertificate> findByCountryCode(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCertificate> findByPriority(int priority) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCertificate> findByContainerCount3(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCertificate> findByPriority2(int priority) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCertificate> findByContainerCount4(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCertificate> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCertificate> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoCertificate> findByCountryCode2(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCertificate> findByLineCount4(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoCertificate> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoCertificate> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByPriority3(int priority) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCertificate> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoCertificate> findByLineCount5(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoCertificate> findByCargoRef5(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoCertificate> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCertificate> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByLineCount6(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoCertificate> findByCargoRef6(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByContainerCount5(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCertificate> findByCountryCode3(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCertificate> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCertificate> findByContactEmail(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoCertificate> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCertificate> findByCountryCode4(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCertificate> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCertificate> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCertificate> findByCargoRef7(String cargoRef) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCertificate> findByLineCount7(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, CARGO_REF, COUNTRY_CODE, PRIORITY, CARGO_CLASS FROM QNM.CARGO_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
