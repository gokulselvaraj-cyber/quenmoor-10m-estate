/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAuditRepository - generated from the policy administration domain model; maintained by hand since 2006-05-03.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads offshore audit for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2012-02-12
 */
@Repository
public class OffshoreAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreAudit> MAPPER = (rs, row) -> {
        OffshoreAudit entity = new OffshoreAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public OffshoreAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreAudit> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByPerilCode(String perilCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreAudit> findByContactEmail(String contactEmail) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreAudit> findByPriority(int priority) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreAudit> findByContactEmail2(String contactEmail) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreAudit> findByQuantity(int quantity) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreAudit> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<OffshoreAudit> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByPriority2(int priority) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreAudit> findByPerilCode2(String perilCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreAudit> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByPriority3(int priority) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreAudit> findByAuditNo2(String auditNo) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<OffshoreAudit> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByPerilCode3(String perilCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreAudit> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByAuditNo3(String auditNo) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<OffshoreAudit> findByContactEmail3(String contactEmail) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreAudit> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByAuditNo4(String auditNo) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<OffshoreAudit> findByQuantity2(int quantity) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreAudit> findByPerilCode4(String perilCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreAudit> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByQuantity3(int quantity) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreAudit> findByQuantity4(int quantity) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreAudit> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByContactEmail4(String contactEmail) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreAudit> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByPortOfDischarge9(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByCurrencyCode10(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByAuditNo5(String auditNo) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<OffshoreAudit> findByOffshoreRef6(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByPerilCode5(String perilCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreAudit> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByPriority4(int priority) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreAudit> findByOffshoreRef7(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByPortOfDischarge10(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAudit> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByAuditNo6(String auditNo) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<OffshoreAudit> findByOffshoreRef8(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreAudit> findByPerilCode6(String perilCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreAudit> findByCurrencyCode11(String currencyCode) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAudit> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAudit> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreAudit> findByContactEmail5(String contactEmail) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreAudit> findByOffshoreRef9(String offshoreRef) {
        String sql = "SELECT AUDIT_NO, OFFSHORE_REF, PORT_OF_LOADING, VOYAGE_REF, PRIORITY FROM QNM.OFFSHORE_AUDIT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
