/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullContainerRepository - generated from the policy administration domain model; maintained by hand since 1997-07-07.
 */
package com.quenmoor.portal.hull;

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
 * Component that loads hull container for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2009-10-14
 */
@Repository
public class HullContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullContainer> MAPPER = (rs, row) -> {
        HullContainer entity = new HullContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public HullContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullContainer> findByVesselName(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<HullContainer> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByVesselName2(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<HullContainer> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullContainer> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByQuantity(int quantity) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullContainer> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullContainer> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullContainer> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullContainer> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullContainer> findByContactEmail(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullContainer> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullContainer> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullContainer> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullContainer> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullContainer> findByQuantity2(int quantity) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullContainer> findByVesselName3(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullContainer> findByContainerNo3(String containerNo) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<HullContainer> findByContainerNo4(String containerNo) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<HullContainer> findByVesselName4(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullContainer> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullContainer> findByHullRef(String hullRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullContainer> findByVesselName5(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullContainer> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByContainerNo5(String containerNo) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<HullContainer> findByVesselName6(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findByVesselName7(String vesselName) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullContainer> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullContainer> findByPortOfLoading10(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullContainer> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullContainer> findByHullRef2(String hullRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullContainer> findByPortOfLoading11(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByHullRef3(String hullRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullContainer> findByPortOfLoading12(String portOfLoading) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullContainer> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullContainer> findByContainerNo6(String containerNo) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<HullContainer> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullContainer> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullContainer> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullContainer> findByHullRef4(String hullRef) {
        String sql = "SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM QNM.HULL_CONTAINER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

}
