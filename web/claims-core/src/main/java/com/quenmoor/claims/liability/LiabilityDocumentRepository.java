/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityDocumentRepository - generated from the policy administration domain model; maintained by hand since 2000-03-28.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts liability document for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-03-16
 */
@Repository
public class LiabilityDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityDocument> MAPPER = (rs, row) -> {
        LiabilityDocument entity = new LiabilityDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public LiabilityDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityDocument> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityDocument> findByContactEmail(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityDocument> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityDocument> findByRemarks(String remarks) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityDocument> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityDocument> findByCountryCode(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<LiabilityDocument> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityDocument> findByContactEmail2(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityDocument> findByRemarks2(String remarks) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityDocument> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findByTreatyRef(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityDocument> findByCountryCode2(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityDocument> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityDocument> findByCountryCode3(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityDocument> findByCountryCode4(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityDocument> findByCountryCode5(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityDocument> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityDocument> findByRemarks3(String remarks) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityDocument> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityDocument> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityDocument> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityDocument> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityDocument> findByContactEmail3(String contactEmail) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityDocument> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, LIABILITY_REF, RESERVE_AMOUNT, PORT_OF_LOADING, TREATY_REF FROM QNM.LIABILITY_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

}
