/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCertificateRepository - generated from the policy administration domain model; maintained by hand since 2019-11-02.
 */
package com.quenmoor.portal.hull;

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
 * Component that approves hull certificate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-09-23
 */
@Repository
public class HullCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullCertificate> MAPPER = (rs, row) -> {
        HullCertificate entity = new HullCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public HullCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullCertificate> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<HullCertificate> findByHullRef(String hullRef) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCertificate> findByLineCount(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCertificate> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByVesselName(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullCertificate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCertificate> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCertificate> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCertificate> findByLineCount2(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCertificate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullCertificate> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullCertificate> findByHullRef2(String hullRef) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCertificate> findByPriority(int priority) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullCertificate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullCertificate> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<HullCertificate> findByContainerCount(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullCertificate> findByVesselName2(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullCertificate> findByHullRef3(String hullRef) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCertificate> findByCertificateNo3(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<HullCertificate> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCertificate> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullCertificate> findByHullRef4(String hullRef) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCertificate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullCertificate> findByLineCount3(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCertificate> findByLineCount4(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCertificate> findByCertificateNo4(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<HullCertificate> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullCertificate> findByLineCount5(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCertificate> findByContainerCount2(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullCertificate> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullCertificate> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullCertificate> findByContainerCount3(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullCertificate> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullCertificate> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullCertificate> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullCertificate> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCertificate> findByPriority2(int priority) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullCertificate> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCertificate> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCertificate> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCertificate> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCertificate> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCertificate> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullCertificate> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, HULL_REF, CONTAINER_COUNT, EXPIRY_DATE, RESERVE_AMOUNT FROM QNM.HULL_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
