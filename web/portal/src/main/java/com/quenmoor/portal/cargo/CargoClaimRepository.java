/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoClaimRepository - generated from the policy administration domain model; maintained by hand since 2004-04-28.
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
 * Component that extracts cargo claim for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2008-10-23
 */
@Repository
public class CargoClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoClaim> MAPPER = (rs, row) -> {
        CargoClaim entity = new CargoClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public CargoClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoClaim> findByContainerCount(int containerCount) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoClaim> findByCargoRef(String cargoRef) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoClaim> findByQuantity(int quantity) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoClaim> findByQuantity2(int quantity) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<CargoClaim> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoClaim> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoClaim> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoClaim> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoClaim> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoClaim> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoClaim> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoClaim> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, CARGO_REF, QUANTITY, CONTAINER_COUNT, BROKER_REF FROM QNM.CARGO_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
