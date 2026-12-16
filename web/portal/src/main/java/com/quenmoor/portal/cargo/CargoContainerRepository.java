/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoContainerRepository - generated from the policy administration domain model; maintained by hand since 2023-12-10.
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
 * Component that archives cargo container for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2019-05-25
 */
@Repository
public class CargoContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoContainer> MAPPER = (rs, row) -> {
        CargoContainer entity = new CargoContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public CargoContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<CargoContainer> findByCargoRef(String cargoRef) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoContainer> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoContainer> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoContainer> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoContainer> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoContainer> findByLineCount(int lineCount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoContainer> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoContainer> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoContainer> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoContainer> findByContactEmail(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoContainer> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoContainer> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoContainer> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoContainer> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoContainer> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoContainer> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, CARGO_REF, LINE_COUNT, CREATED_TS, LIEN_FLAG FROM QNM.CARGO_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
