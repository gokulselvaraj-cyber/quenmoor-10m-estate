/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullTariffRepository - generated from the policy administration domain model; maintained by hand since 2018-08-03.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens hull tariff once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2006-04-23
 */
@Repository
public class HullTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullTariff> MAPPER = (rs, row) -> {
        HullTariff entity = new HullTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public HullTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullTariff> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTariff> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullTariff> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByContainerCount(int containerCount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTariff> findByTreatyRef(String treatyRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullTariff> findByVesselName(String vesselName) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullTariff> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<HullTariff> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<HullTariff> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByContainerCount2(int containerCount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTariff> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullTariff> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTariff> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByVesselName2(String vesselName) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullTariff> findByCountryCode(String countryCode) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullTariff> findByVesselName3(String vesselName) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullTariff> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullTariff> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullTariff> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullTariff> findByCreatedBy(String createdBy) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullTariff> findByVesselName4(String vesselName) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullTariff> findByCountryCode2(String countryCode) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullTariff> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByVesselName5(String vesselName) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullTariff> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByContainerCount3(int containerCount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTariff> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTariff> findByCountryCode3(String countryCode) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullTariff> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullTariff> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullTariff> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTariff> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullTariff> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullTariff> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTariff> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullTariff> findByContainerCount4(int containerCount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTariff> findByCreatedBy2(String createdBy) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullTariff> findByTariffNo3(String tariffNo) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<HullTariff> findByContainerCount5(int containerCount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTariff> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullTariff> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTariff> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullTariff> findByVesselName6(String vesselName) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullTariff> findByHullRef(String hullRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTariff> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullTariff> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullTariff> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTariff> findByCreatedBy3(String createdBy) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullTariff> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTariff> findByHullRef2(String hullRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTariff> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTariff> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullTariff> findByTariffNo4(String tariffNo) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<HullTariff> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, HULL_REF, COUNTRY_CODE, CURRENCY_CODE, CREATED_TS FROM QNM.HULL_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

}
