/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2017-08-07.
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
 * Component that posts hull surveyor when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1994-11-12
 */
@Repository
public class HullSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullSurveyor> MAPPER = (rs, row) -> {
        HullSurveyor entity = new HullSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public HullSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<HullSurveyor> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByHullRef(String hullRef) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullSurveyor> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullSurveyor> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullSurveyor> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByCreatedBy(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSurveyor> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullSurveyor> findByCargoClass(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByQuantity(int quantity) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullSurveyor> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullSurveyor> findByContactEmail(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullSurveyor> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSurveyor> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByHullRef2(String hullRef) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullSurveyor> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByRemarks(String remarks) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullSurveyor> findByCreatedBy3(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSurveyor> findByCreatedBy4(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSurveyor> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<HullSurveyor> findByCargoClass4(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByQuantity2(int quantity) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullSurveyor> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findByCreatedBy5(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSurveyor> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByRemarks2(String remarks) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullSurveyor> findByHullRef3(String hullRef) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullSurveyor> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByCargoClass5(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByCreatedBy6(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullSurveyor> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByHullRef4(String hullRef) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullSurveyor> findByRemarks3(String remarks) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullSurveyor> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullSurveyor> findByHullRef5(String hullRef) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullSurveyor> findByRemarks4(String remarks) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<HullSurveyor> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullSurveyor> findByCargoClass6(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullSurveyor> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullSurveyor> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullSurveyor> findByRemarks5(String remarks) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullSurveyor> findByCargoClass7(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByCargoClass8(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullSurveyor> findByCargoClass9(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullSurveyor> findByRemarks6(String remarks) {
        String sql = "SELECT SURVEYOR_NO, HULL_REF, REMARKS, LIEN_FLAG, CONTACT_EMAIL FROM QNM.HULL_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
