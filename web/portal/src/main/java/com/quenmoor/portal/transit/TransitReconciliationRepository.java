/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2021-08-26.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves transit reconciliation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2021-07-10
 */
@Repository
public class TransitReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitReconciliation> MAPPER = (rs, row) -> {
        TransitReconciliation entity = new TransitReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public TransitReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitReconciliation> findByCargoClass(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReconciliation> findByTransitRef(String transitRef) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReconciliation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitReconciliation> findByContactEmail(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitReconciliation> findByQuantity(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitReconciliation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReconciliation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitReconciliation> findByRemarks(String remarks) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitReconciliation> findByQuantity2(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitReconciliation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitReconciliation> findByRemarks2(String remarks) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitReconciliation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<TransitReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<TransitReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<TransitReconciliation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReconciliation> findByCargoClass5(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReconciliation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitReconciliation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitReconciliation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitReconciliation> findByQuantity3(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitReconciliation> findByTransitRef2(String transitRef) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReconciliation> findByTransitRef3(String transitRef) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitReconciliation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitReconciliation> findByCargoClass6(String cargoClass) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitReconciliation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitReconciliation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitReconciliation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM QNM.TRANSIT_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
