/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2010-07-23.
 */
package com.quenmoor.portal.reinsurance;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads reinsurance endorsement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2007-11-23
 */
@Repository
public class ReinsuranceEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceEndorsement> MAPPER = (rs, row) -> {
        ReinsuranceEndorsement entity = new ReinsuranceEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public ReinsuranceEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceEndorsement> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceEndorsement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceEndorsement> findByRemarks(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceEndorsement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ReinsuranceEndorsement> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceEndorsement> findByRemarks2(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ReinsuranceEndorsement> findByRemarks3(String remarks) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceEndorsement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceEndorsement> findByCargoClass(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<ReinsuranceEndorsement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceEndorsement> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceEndorsement> findByStatusCode(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceEndorsement> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceEndorsement> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceEndorsement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceEndorsement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, REINSURANCE_REF, UPDATED_TS, STATUS_CODE, LIEN_FLAG FROM QNM.REINSURANCE_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
