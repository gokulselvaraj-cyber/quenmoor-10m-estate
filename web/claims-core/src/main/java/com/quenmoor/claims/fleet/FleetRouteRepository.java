/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRouteRepository - generated from the policy administration domain model; maintained by hand since 1995-12-23.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts fleet route once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2009-07-02
 */
@Repository
public class FleetRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetRoute> MAPPER = (rs, row) -> {
        FleetRoute entity = new FleetRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public FleetRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetRoute> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRoute> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRoute> findByContactEmail(String contactEmail) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetRoute> findByFleetRef(String fleetRef) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRoute> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRoute> findByQuantity(int quantity) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetRoute> findByFleetRef2(String fleetRef) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRoute> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRoute> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRoute> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRoute> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRoute> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRoute> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<FleetRoute> findByQuantity2(int quantity) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetRoute> findByQuantity3(int quantity) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetRoute> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRoute> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM QNM.FLEET_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

}
