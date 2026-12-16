/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCarrierRepository - generated from the policy administration domain model; maintained by hand since 1996-08-23.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses fleet carrier once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1998-12-14
 */
@Repository
public class FleetCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCarrier> MAPPER = (rs, row) -> {
        FleetCarrier entity = new FleetCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public FleetCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCarrier> findByContactEmail(String contactEmail) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCarrier> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<FleetCarrier> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetCarrier> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetCarrier> findByPerilCode(String perilCode) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetCarrier> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<FleetCarrier> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCarrier> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetCarrier> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetCarrier> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCarrier> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCarrier> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCarrier> findByFleetRef(String fleetRef) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCarrier> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCarrier> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCarrier> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetCarrier> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCarrier> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCarrier> findByInsuredName2(String insuredName) {
        String sql = "SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM QNM.FLEET_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
