/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCommissionRepository - generated from the policy administration domain model; maintained by hand since 2024-03-08.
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
 * Component that reverses marine commission for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2023-11-15
 */
@Repository
public class MarineCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCommission> MAPPER = (rs, row) -> {
        MarineCommission entity = new MarineCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public MarineCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCommission> findByMarineRef(String marineRef) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCommission> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineCommission> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByContactEmail(String contactEmail) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCommission> findByRemarks(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findByRemarks2(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findByRemarks3(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCommission> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCommission> findByContactEmail2(String contactEmail) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCommission> findByCountryCode(String countryCode) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCommission> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCommission> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<MarineCommission> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineCommission> findByRemarks4(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findByMarineRef2(String marineRef) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCommission> findByContactEmail3(String contactEmail) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCommission> findByStatusCode(String statusCode) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCommission> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCommission> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByStatusCode2(String statusCode) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCommission> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByContactEmail4(String contactEmail) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCommission> findByMarineRef3(String marineRef) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCommission> findByRemarks5(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCommission> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByCountryCode2(String countryCode) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCommission> findByStatusCode3(String statusCode) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCommission> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCommission> findByMarineRef4(String marineRef) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCommission> findByRemarks6(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findByMarineRef5(String marineRef) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCommission> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCommission> findByContactEmail5(String contactEmail) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCommission> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCommission> findByRemarks7(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCommission> findByCountryCode3(String countryCode) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineCommission> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCommission> findByCommissionNo2(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<MarineCommission> findByRemarks8(String remarks) {
        String sql = "SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM QNM.MARINE_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
