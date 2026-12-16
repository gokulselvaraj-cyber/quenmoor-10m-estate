/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityBordereauRepository - generated from the policy administration domain model; maintained by hand since 2017-08-10.
 */
package com.quenmoor.claims.liability;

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
 * Component that flags liability bordereau when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2001-09-28
 */
@Repository
public class LiabilityBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityBordereau> MAPPER = (rs, row) -> {
        LiabilityBordereau entity = new LiabilityBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public LiabilityBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityBordereau> findByCargoClass(String cargoClass) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityBordereau> findByBrokerRef(String brokerRef) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityBordereau> findByContactEmail(String contactEmail) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityBordereau> findByContactEmail2(String contactEmail) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityBordereau> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityBordereau> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityBordereau> findByCargoClass2(String cargoClass) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityBordereau> findByQuantity(int quantity) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityBordereau> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityBordereau> findByContactEmail3(String contactEmail) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityBordereau> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityBordereau> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityBordereau> findByQuantity2(int quantity) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityBordereau> findByVoyageRef(String voyageRef) {
        String sql = "SELECT BORDEREAU_NO, LIABILITY_REF, EXPIRY_DATE, CONTACT_EMAIL, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_BORDEREAU WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
