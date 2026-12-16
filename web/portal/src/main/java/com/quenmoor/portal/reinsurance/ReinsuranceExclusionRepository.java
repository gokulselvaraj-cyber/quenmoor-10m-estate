/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceExclusionRepository - generated from the policy administration domain model; maintained by hand since 2007-01-17.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates reinsurance exclusion after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1996-05-09
 */
@Repository
public class ReinsuranceExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceExclusion> MAPPER = (rs, row) -> {
        ReinsuranceExclusion entity = new ReinsuranceExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public ReinsuranceExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceExclusion> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExclusion> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ReinsuranceExclusion> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceExclusion> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceExclusion> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ReinsuranceExclusion> findByRemarks(String remarks) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExclusion> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExclusion> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceExclusion> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceExclusion> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceExclusion> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceExclusion> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExclusion> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExclusion> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByContactEmail3(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ReinsuranceExclusion> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExclusion> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExclusion> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceExclusion> findByContactEmail4(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExclusion> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceExclusion> findByContactEmail5(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceExclusion> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceExclusion> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceExclusion> findByRemarks2(String remarks) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExclusion> findByRemarks3(String remarks) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExclusion> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceExclusion> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByExclusionNo4(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceExclusion> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExclusion> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceExclusion> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceExclusion> findByExclusionNo5(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<ReinsuranceExclusion> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExclusion> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceExclusion> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExclusion> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceExclusion> findByInsuredName5(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceExclusion> findByRemarks4(String remarks) {
        String sql = "SELECT EXCLUSION_NO, REINSURANCE_REF, REMARKS, LIEN_FLAG, TREATY_REF FROM QNM.REINSURANCE_EXCLUSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
