/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCessionRepository - generated from the policy administration domain model; maintained by hand since 2005-08-26.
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
 * Component that re-rates fleet cession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2019-11-14
 */
@Repository
public class FleetCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCession> MAPPER = (rs, row) -> {
        FleetCession entity = new FleetCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public FleetCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCession> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCession> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCession> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<FleetCession> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCession> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCession> findByFleetRef(String fleetRef) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCession> findByRemarks(String remarks) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCession> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCession> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCession> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCession> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCession> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCession> findByQuantity(int quantity) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCession> findByFleetRef3(String fleetRef) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCession> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCession> findByQuantity2(int quantity) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCession> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCession> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCession> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<FleetCession> findByFleetRef4(String fleetRef) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCession> findByRemarks2(String remarks) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCession> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCession> findByQuantity3(int quantity) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCession> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCession> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<FleetCession> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCession> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetCession> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetCession> findByQuantity4(int quantity) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCession> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCession> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetCession> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCession> findByQuantity5(int quantity) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCession> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCession> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCession> findByRemarks3(String remarks) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCession> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetCession> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCession> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCession> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCession> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetCession> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCession> findByQuantity6(int quantity) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCession> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM QNM.FLEET_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
