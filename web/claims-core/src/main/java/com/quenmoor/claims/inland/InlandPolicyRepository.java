/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPolicyRepository - generated from the policy administration domain model; maintained by hand since 1995-11-19.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives inland policy when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1994-04-06
 */
@Repository
public class InlandPolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandPolicy> MAPPER = (rs, row) -> {
        InlandPolicy entity = new InlandPolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public InlandPolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandPolicy> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPolicy> findByInlandRef(String inlandRef) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPolicy> findByPerilCode(String perilCode) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandPolicy> findByPerilCode2(String perilCode) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandPolicy> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPolicy> findByInlandRef2(String inlandRef) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPolicy> findByCreatedBy(String createdBy) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandPolicy> findByQuantity(int quantity) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPolicy> findByQuantity2(int quantity) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPolicy> findByTreatyRef(String treatyRef) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandPolicy> findByCreatedBy2(String createdBy) {
        String sql = "SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.INLAND_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
