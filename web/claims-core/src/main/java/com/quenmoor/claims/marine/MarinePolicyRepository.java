/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePolicyRepository - generated from the policy administration domain model; maintained by hand since 2008-01-10.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches marine policy when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2005-07-15
 */
@Repository
public class MarinePolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarinePolicy> MAPPER = (rs, row) -> {
        MarinePolicy entity = new MarinePolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public MarinePolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarinePolicy> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePolicy> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarinePolicy> findByVoyageRef(String voyageRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarinePolicy> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePolicy> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePolicy> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePolicy> findByTreatyRef(String treatyRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePolicy> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarinePolicy> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarinePolicy> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarinePolicy> findByMarineRef(String marineRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePolicy> findByVesselName(String vesselName) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePolicy> findByVesselName2(String vesselName) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarinePolicy> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePolicy> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarinePolicy> findByMarineRef2(String marineRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarinePolicy> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarinePolicy> findByPolicyNo(String policyNo) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<MarinePolicy> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarinePolicy> findByLineCount(int lineCount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarinePolicy> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarinePolicy> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarinePolicy> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarinePolicy> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarinePolicy> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarinePolicy> findByLineCount2(int lineCount) {
        String sql = "SELECT POLICY_NO, MARINE_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_LOADING FROM QNM.MARINE_POLICY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
