/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoTreatyRepository - generated from the policy administration domain model; maintained by hand since 2025-05-02.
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
 * Component that archives cargo treaty once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2008-03-15
 */
@Repository
public class CargoTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoTreaty> MAPPER = (rs, row) -> {
        CargoTreaty entity = new CargoTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public CargoTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoTreaty> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoTreaty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoTreaty> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoTreaty> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoTreaty> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoTreaty> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<CargoTreaty> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoTreaty> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoTreaty> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoTreaty> findByCargoRef(String cargoRef) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoTreaty> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoTreaty> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoTreaty> findByTreatyNo2(String treatyNo) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<CargoTreaty> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoTreaty> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoTreaty> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoTreaty> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoTreaty> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoTreaty> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoTreaty> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoTreaty> findByTreatyNo3(String treatyNo) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<CargoTreaty> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoTreaty> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByCargoRef2(String cargoRef) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoTreaty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoTreaty> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoTreaty> findByRatePct9(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoTreaty> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT TREATY_NO, CARGO_REF, CREATED_TS, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.CARGO_TREATY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
