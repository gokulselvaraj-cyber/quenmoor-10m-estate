/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePremiumRepository - generated from the policy administration domain model; maintained by hand since 1997-05-09.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives reinsurance premium for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1994-10-10
 */
@Repository
public class ReinsurancePremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsurancePremium> MAPPER = (rs, row) -> {
        ReinsurancePremium entity = new ReinsurancePremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public ReinsurancePremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsurancePremium> findByCreatedBy(String createdBy) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePremium> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsurancePremium> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePremium> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsurancePremium> findByCountryCode(String countryCode) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsurancePremium> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsurancePremium> findByInsuredName(String insuredName) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsurancePremium> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsurancePremium> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePremium> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePremium> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsurancePremium> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsurancePremium> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsurancePremium> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, REINSURANCE_REF, CONTACT_EMAIL, EFFECTIVE_DATE, VOYAGE_REF FROM QNM.REINSURANCE_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
