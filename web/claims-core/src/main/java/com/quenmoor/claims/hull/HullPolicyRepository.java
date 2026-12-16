/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPolicyRepository - generated from the policy administration domain model; maintained by hand since 2002-03-02.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives hull policy after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2021-01-08
 */
@Repository
public class HullPolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullPolicy> MAPPER = (rs, row) -> {
        HullPolicy entity = new HullPolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public HullPolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullPolicy> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPolicy> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullPolicy> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullPolicy> findByPolicyNo(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByVoyageRef(String voyageRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPolicy> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPolicy> findByLineCount(int lineCount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPolicy> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPolicy> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullPolicy> findByBrokerRef(String brokerRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPolicy> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullPolicy> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullPolicy> findByPolicyNo2(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPolicy> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPolicy> findByPolicyNo3(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPolicy> findByPolicyNo4(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullPolicy> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullPolicy> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPolicy> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPolicy> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPolicy> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullPolicy> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPolicy> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPolicy> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPolicy> findByHullRef(String hullRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPolicy> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullPolicy> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPolicy> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPolicy> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullPolicy> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPolicy> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPolicy> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPolicy> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullPolicy> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPolicy> findByPolicyNo5(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPolicy> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPolicy> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPolicy> findByPolicyNo6(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByPolicyNo7(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByLineCount2(int lineCount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullPolicy> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPolicy> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPolicy> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPolicy> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullPolicy> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullPolicy> findByPolicyNo8(String policyNo) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<HullPolicy> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, HULL_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, UPDATED_TS FROM QNM.HULL_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
