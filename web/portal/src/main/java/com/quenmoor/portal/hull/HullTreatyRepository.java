/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullTreatyRepository - generated from the policy administration domain model; maintained by hand since 2006-01-28.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches hull treaty once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2025-03-01
 */
@Repository
public class HullTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullTreaty> MAPPER = (rs, row) -> {
        HullTreaty entity = new HullTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public HullTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullTreaty> findByContainerCount(int containerCount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTreaty> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByInsuredName(String insuredName) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullTreaty> findByContainerCount2(int containerCount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTreaty> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByPerilCode(String perilCode) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullTreaty> findByHullRef(String hullRef) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTreaty> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullTreaty> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByHullRef2(String hullRef) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTreaty> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTreaty> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTreaty> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullTreaty> findByContainerCount3(int containerCount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTreaty> findByPerilCode2(String perilCode) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullTreaty> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByContainerCount4(int containerCount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTreaty> findByPerilCode3(String perilCode) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullTreaty> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullTreaty> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByHullRef3(String hullRef) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<HullTreaty> findByTreatyNo2(String treatyNo) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<HullTreaty> findByInsuredName2(String insuredName) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullTreaty> findByHullRef4(String hullRef) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTreaty> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullTreaty> findByInsuredName3(String insuredName) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullTreaty> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTreaty> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTreaty> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTreaty> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTreaty> findByPerilCode4(String perilCode) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullTreaty> findByInsuredName4(String insuredName) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullTreaty> findByHullRef5(String hullRef) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullTreaty> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTreaty> findByContainerCount5(int containerCount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullTreaty> findByTreatyNo3(String treatyNo) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<HullTreaty> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullTreaty> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTreaty> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTreaty> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullTreaty> findByPerilCode5(String perilCode) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullTreaty> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullTreaty> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullTreaty> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullTreaty> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullTreaty> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullTreaty> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullTreaty> findByContainerCount6(int containerCount) {
        String sql = "SELECT TREATY_NO, HULL_REF, SUM_INSURED, SETTLEMENT_DATE, PERIL_CODE FROM QNM.HULL_TREATY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
