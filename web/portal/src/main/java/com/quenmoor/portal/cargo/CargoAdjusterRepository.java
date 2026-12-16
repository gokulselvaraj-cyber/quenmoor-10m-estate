/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoAdjusterRepository - generated from the policy administration domain model; maintained by hand since 2000-12-24.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags cargo adjuster for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2015-12-13
 */
@Repository
public class CargoAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoAdjuster> MAPPER = (rs, row) -> {
        CargoAdjuster entity = new CargoAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public CargoAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoAdjuster> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByQuantity(int quantity) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAdjuster> findByRemarks(String remarks) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<CargoAdjuster> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoAdjuster> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoAdjuster> findByContactEmail(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAdjuster> findByQuantity2(int quantity) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAdjuster> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoAdjuster> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoAdjuster> findByAdjusterNo2(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<CargoAdjuster> findByRemarks2(String remarks) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoAdjuster> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoAdjuster> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoAdjuster> findByAdjusterNo3(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<CargoAdjuster> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAdjuster> findByCargoRef(String cargoRef) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAdjuster> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoAdjuster> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByQuantity3(int quantity) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAdjuster> findByQuantity4(int quantity) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAdjuster> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoAdjuster> findByQuantity5(int quantity) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAdjuster> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAdjuster> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByRemarks3(String remarks) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoAdjuster> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoAdjuster> findByContactEmail4(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAdjuster> findByQuantity6(int quantity) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAdjuster> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoAdjuster> findByAdjusterNo4(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<CargoAdjuster> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoAdjuster> findByCargoRef2(String cargoRef) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAdjuster> findByCargoRef3(String cargoRef) {
        String sql = "SELECT ADJUSTER_NO, CARGO_REF, QUANTITY, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.CARGO_ADJUSTER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

}
