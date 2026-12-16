/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetVesselRepository - generated from the policy administration domain model; maintained by hand since 2021-07-04.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates fleet vessel for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2003-01-04
 */
@Repository
public class FleetVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetVessel> MAPPER = (rs, row) -> {
        FleetVessel entity = new FleetVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public FleetVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetVessel> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<FleetVessel> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByInsuredName(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findByContactEmail(String contactEmail) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetVessel> findByInsuredName2(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByContactEmail2(String contactEmail) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetVessel> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByFleetRef(String fleetRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetVessel> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetVessel> findByContactEmail3(String contactEmail) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetVessel> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetVessel> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetVessel> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByInsuredName3(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetVessel> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findByInsuredName4(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByInsuredName5(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<FleetVessel> findByInsuredName6(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetVessel> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findByFleetRef2(String fleetRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetVessel> findByFleetRef3(String fleetRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetVessel> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetVessel> findByFleetRef4(String fleetRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetVessel> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetVessel> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByFleetRef5(String fleetRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetVessel> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetVessel> findByFleetRef6(String fleetRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetVessel> findByPortOfDischarge9(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetVessel> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetVessel> findByInsuredName7(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByPortOfDischarge10(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetVessel> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetVessel> findByInsuredName8(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetVessel> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetVessel> findByInsuredName9(String insuredName) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetVessel> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, FLEET_REF, EFFECTIVE_DATE, SUM_INSURED, INSURED_NAME FROM QNM.FLEET_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
