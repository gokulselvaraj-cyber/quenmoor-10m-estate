/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2017-01-18.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves hull reconciliation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2010-01-22
 */
@Repository
public class HullReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullReconciliation> MAPPER = (rs, row) -> {
        HullReconciliation entity = new HullReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public HullReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullReconciliation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByInsuredName(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByContactEmail(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullReconciliation> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByHullRef(String hullRef) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReconciliation> findByStatusCode(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReconciliation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullReconciliation> findByQuantity(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullReconciliation> findByPerilCode(String perilCode) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<HullReconciliation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullReconciliation> findByStatusCode2(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReconciliation> findByQuantity2(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullReconciliation> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByHullRef2(String hullRef) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReconciliation> findByHullRef3(String hullRef) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReconciliation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullReconciliation> findByInsuredName5(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullReconciliation> findByStatusCode3(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReconciliation> findByInsuredName6(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByQuantity3(int quantity) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullReconciliation> findByInsuredName7(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<HullReconciliation> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<HullReconciliation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullReconciliation> findByHullRef4(String hullRef) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReconciliation> findByHullRef5(String hullRef) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReconciliation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullReconciliation> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByInsuredName8(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByReconciliationNo4(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<HullReconciliation> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullReconciliation> findByContactEmail4(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullReconciliation> findByInsuredName9(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByContactEmail5(String contactEmail) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullReconciliation> findByInsuredName10(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullReconciliation> findByHullRef6(String hullRef) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReconciliation> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullReconciliation> findByPerilCode2(String perilCode) {
        String sql = "SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM QNM.HULL_RECONCILIATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
