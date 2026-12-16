/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRouteRepository - generated from the policy administration domain model; maintained by hand since 2017-11-28.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on liability route for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2013-09-05
 */
@Repository
public class LiabilityRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityRoute> MAPPER = (rs, row) -> {
        LiabilityRoute entity = new LiabilityRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public LiabilityRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityRoute> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByContactEmail(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRoute> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityRoute> findByRemarks(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityRoute> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRoute> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<LiabilityRoute> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRoute> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByRemarks2(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityRoute> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityRoute> findByPerilCode(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRoute> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByPerilCode2(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<LiabilityRoute> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityRoute> findByPerilCode3(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByRemarks3(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<LiabilityRoute> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityRoute> findByRemarks4(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityRoute> findByRemarks5(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityRoute> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityRoute> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRoute> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<LiabilityRoute> findByContactEmail4(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityRoute> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityRoute> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityRoute> findByPerilCode4(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByPerilCode5(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByRemarks6(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityRoute> findByContactEmail5(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityRoute> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<LiabilityRoute> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByPerilCode6(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByContactEmail6(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityRoute> findByContactEmail7(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityRoute> findByContactEmail8(String contactEmail) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRoute> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityRoute> findByPerilCode7(String perilCode) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityRoute> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRoute> findByRemarks7(String remarks) {
        String sql = "SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM QNM.LIABILITY_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
