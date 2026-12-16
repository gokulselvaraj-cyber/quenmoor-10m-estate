/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReferralRepository - generated from the policy administration domain model; maintained by hand since 2022-07-12.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses fleet referral for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2024-07-21
 */
@Repository
public class FleetReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetReferral> MAPPER = (rs, row) -> {
        FleetReferral entity = new FleetReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public FleetReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetReferral> findByCountryCode(String countryCode) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetReferral> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReferral> findByBrokerRef(String brokerRef) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetReferral> findByRemarks(String remarks) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetReferral> findByRemarks2(String remarks) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetReferral> findByQuantity(int quantity) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetReferral> findByQuantity2(int quantity) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<FleetReferral> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReferral> findByContactEmail(String contactEmail) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetReferral> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReferral> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReferral> findByFleetRef(String fleetRef) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReferral> findByContactEmail2(String contactEmail) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetReferral> findByTreatyRef(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetReferral> findByRemarks3(String remarks) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetReferral> findByRemarks4(String remarks) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetReferral> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetReferral> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReferral> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReferral> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReferral> findByContactEmail3(String contactEmail) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetReferral> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetReferral> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT REFERRAL_NO, FLEET_REF, COUNTRY_CODE, TREATY_REF, CANCELLED_FLAG FROM QNM.FLEET_REFERRAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
