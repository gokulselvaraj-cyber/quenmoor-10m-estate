/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoClauseRepository - generated from the policy administration domain model; maintained by hand since 2016-09-25.
 */
package com.quenmoor.claims.cargo;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on cargo clause for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-04-02
 */
@Repository
public class CargoClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoClause> MAPPER = (rs, row) -> {
        CargoClause entity = new CargoClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public CargoClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoClause> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoClause> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoClause> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<CargoClause> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoClause> findByInsuredName(String insuredName) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoClause> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoClause> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoClause> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoClause> findByCargoRef(String cargoRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoClause> findByLineCount(int lineCount) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoClause> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoClause> findByLineCount2(int lineCount) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoClause> findByClauseNo2(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<CargoClause> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoClause> findByStatusCode(String statusCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoClause> findByPerilCode(String perilCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoClause> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoClause> findByContactEmail(String contactEmail) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoClause> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoClause> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoClause> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoClause> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoClause> findByCargoRef3(String cargoRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoClause> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoClause> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoClause> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoClause> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoClause> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoClause> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoClause> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoClause> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoClause> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoClause> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoClause> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoClause> findByClauseNo3(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<CargoClause> findByPerilCode2(String perilCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoClause> findByStatusCode2(String statusCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoClause> findByCargoRef4(String cargoRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoClause> findByPerilCode3(String perilCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoClause> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoClause> findByLineCount3(int lineCount) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoClause> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoClause> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoClause> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CLAUSE_NO, CARGO_REF, PERIL_CODE, VOYAGE_REF, SURVEYOR_REF FROM QNM.CARGO_CLAUSE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
