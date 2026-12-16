/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoBordereauRepository - generated from the policy administration domain model; maintained by hand since 1996-02-16.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on cargo bordereau for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1996-11-07
 */
@Repository
public class CargoBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoBordereau> MAPPER = (rs, row) -> {
        CargoBordereau entity = new CargoBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public CargoBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoBordereau> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoBordereau> findByCreatedBy(String createdBy) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoBordereau> findByStatusCode(String statusCode) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoBordereau> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoBordereau> findByCargoRef(String cargoRef) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoBordereau> findByCreatedBy2(String createdBy) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoBordereau> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoBordereau> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoBordereau> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoBordereau> findByStatusCode2(String statusCode) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoBordereau> findByBordereauNo(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<CargoBordereau> findByStatusCode3(String statusCode) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoBordereau> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoBordereau> findByCargoRef2(String cargoRef) {
        String sql = "SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM QNM.CARGO_BORDEREAU WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

}
