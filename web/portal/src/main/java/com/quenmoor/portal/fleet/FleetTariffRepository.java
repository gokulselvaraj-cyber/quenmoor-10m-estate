/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetTariffRepository - generated from the policy administration domain model; maintained by hand since 2014-03-06.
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
 * Component that archives fleet tariff before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2021-07-09
 */
@Repository
public class FleetTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetTariff> MAPPER = (rs, row) -> {
        FleetTariff entity = new FleetTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public FleetTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetTariff> findByContainerCount(int containerCount) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetTariff> findByContactEmail(String contactEmail) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetTariff> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<FleetTariff> findByTreatyRef(String treatyRef) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetTariff> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetTariff> findByInsuredName(String insuredName) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetTariff> findByContainerCount2(int containerCount) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetTariff> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetTariff> findByCargoClass(String cargoClass) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetTariff> findByContactEmail2(String contactEmail) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetTariff> findByVoyageRef(String voyageRef) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetTariff> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<FleetTariff> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetTariff> findByCargoClass2(String cargoClass) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetTariff> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findByTariffNo3(String tariffNo) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<FleetTariff> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetTariff> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetTariff> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetTariff> findByContactEmail3(String contactEmail) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetTariff> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetTariff> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findByContainerCount3(int containerCount) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetTariff> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetTariff> findByInsuredName2(String insuredName) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetTariff> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetTariff> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findByTariffNo4(String tariffNo) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<FleetTariff> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetTariff> findByPriority(int priority) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetTariff> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetTariff> findByPriority2(int priority) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetTariff> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetTariff> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetTariff> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetTariff> findBySumInsured9(BigDecimal sumInsured) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetTariff> findByCargoClass3(String cargoClass) {
        String sql = "SELECT TARIFF_NO, FLEET_REF, SUM_INSURED, TREATY_REF, CONTAINER_COUNT FROM QNM.FLEET_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
