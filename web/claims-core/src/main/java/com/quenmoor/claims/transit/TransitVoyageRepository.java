/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitVoyageRepository - generated from the policy administration domain model; maintained by hand since 2018-12-06.
 */
package com.quenmoor.claims.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates transit voyage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2011-01-22
 */
@Repository
public class TransitVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitVoyage> MAPPER = (rs, row) -> {
        TransitVoyage entity = new TransitVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public TransitVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitVoyage> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitVoyage> findByCountryCode(String countryCode) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitVoyage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitVoyage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<TransitVoyage> findByTransitRef(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByInsuredName(String insuredName) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitVoyage> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitVoyage> findByContactEmail(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitVoyage> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<TransitVoyage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitVoyage> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findByInsuredName2(String insuredName) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitVoyage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitVoyage> findByVoyageNo3(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<TransitVoyage> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitVoyage> findByInsuredName3(String insuredName) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitVoyage> findByLineCount(int lineCount) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitVoyage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitVoyage> findByVoyageNo4(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<TransitVoyage> findByLineCount2(int lineCount) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitVoyage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitVoyage> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitVoyage> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitVoyage> findByTransitRef2(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByInsuredName4(String insuredName) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitVoyage> findByCountryCode2(String countryCode) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitVoyage> findByTransitRef3(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByTransitRef4(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByTransitRef5(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByTransitRef6(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByCountryCode3(String countryCode) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitVoyage> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitVoyage> findByTransitRef7(String transitRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitVoyage> findByLineCount3(int lineCount) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitVoyage> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM QNM.TRANSIT_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
