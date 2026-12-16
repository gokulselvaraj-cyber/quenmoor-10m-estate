/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInsuredRepository - generated from the policy administration domain model; maintained by hand since 2019-04-27.
 */
package com.quenmoor.claims.hull;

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
 * Component that re-rates hull insured ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1997-08-19
 */
@Repository
public class HullInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullInsured> MAPPER = (rs, row) -> {
        HullInsured entity = new HullInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public HullInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullInsured> findByContainerCount(int containerCount) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullInsured> findByQuantity(int quantity) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullInsured> findByRemarks(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullInsured> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullInsured> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInsured> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByRemarks2(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByHullRef(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByRemarks3(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByHullRef2(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullInsured> findByQuantity2(int quantity) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullInsured> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInsured> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByRemarks4(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInsured> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByHullRef3(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByInsuredNo2(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullInsured> findByRemarks5(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullInsured> findByHullRef4(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByInsuredNo3(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByRemarks6(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByInsuredNo4(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullInsured> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByQuantity3(int quantity) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullInsured> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByHullRef5(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByQuantity4(int quantity) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullInsured> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByInsuredNo5(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByInsuredNo6(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInsured> findByRemarks7(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByHullRef6(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByRatePct9(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByInsuredNo7(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullInsured> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInsured> findByCargoClass4(String cargoClass) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullInsured> findByContainerCount5(int containerCount) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullInsured> findByHullRef7(String hullRef) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInsured> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInsured> findByInsuredNo8(String insuredNo) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<HullInsured> findByRemarks8(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByRatePct10(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInsured> findByRemarks9(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByRatePct11(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullInsured> findByRemarks10(String remarks) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInsured> findByContainerCount6(int containerCount) {
        String sql = "SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM QNM.HULL_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
