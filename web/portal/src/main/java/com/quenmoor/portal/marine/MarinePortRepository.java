/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePortRepository - generated from the policy administration domain model; maintained by hand since 1997-05-13.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves marine port once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1995-07-06
 */
@Repository
public class MarinePortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarinePort> MAPPER = (rs, row) -> {
        MarinePort entity = new MarinePort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public MarinePortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarinePort> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePort> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePort> findByPriority(int priority) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarinePort> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarinePort> findByContainerCount(int containerCount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarinePort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePort> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByInsuredName2(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePort> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByPriority2(int priority) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarinePort> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarinePort> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePort> findByPortNo5(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByPortNo6(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePort> findByInsuredName3(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByContainerCount2(int containerCount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarinePort> findByContainerCount3(int containerCount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarinePort> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePort> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarinePort> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePort> findByInsuredName4(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarinePort> findByContainerCount4(int containerCount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarinePort> findByMarineRef(String marineRef) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePort> findByContainerCount5(int containerCount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarinePort> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarinePort> findByInsuredName5(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByPriority3(int priority) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarinePort> findByMarineRef2(String marineRef) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePort> findByInsuredName6(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePort> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarinePort> findByPortNo7(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarinePort> findByInsuredName7(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByPortNo8(String portNo) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<MarinePort> findByInsuredName8(String insuredName) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarinePort> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePort> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePort> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM QNM.MARINE_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
