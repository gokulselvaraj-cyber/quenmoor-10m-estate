/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2017-02-18.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens fleet reconciliation for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-09-09
 */
@Repository
public class FleetReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetReconciliation> MAPPER = (rs, row) -> {
        FleetReconciliation entity = new FleetReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public FleetReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetReconciliation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetReconciliation> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByInsuredName(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByFleetRef(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByFleetRef2(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByFleetRef3(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByFleetRef4(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<FleetReconciliation> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByFleetRef5(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByFleetRef6(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetReconciliation> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetReconciliation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetReconciliation> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByFleetRef7(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByCancelledFlag10(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByCancelledFlag11(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByInsuredName5(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<FleetReconciliation> findByInsuredName6(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByFleetRef8(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<FleetReconciliation> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetReconciliation> findByFleetRef9(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByCancelledFlag12(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetReconciliation> findByFleetRef10(String fleetRef) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReconciliation> findByInsuredName7(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetReconciliation> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetReconciliation> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetReconciliation> findByCancelledFlag13(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReconciliation> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, FLEET_REF, EFFECTIVE_DATE, INSURED_NAME, EXPIRY_DATE FROM QNM.FLEET_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
