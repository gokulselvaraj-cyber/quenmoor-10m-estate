/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageHoldRepository - generated from the policy administration domain model; maintained by hand since 2006-08-14.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts storage hold for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2014-10-10
 */
@Repository
public class StorageHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageHold> MAPPER = (rs, row) -> {
        StorageHold entity = new StorageHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public StorageHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageHold> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageHold> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByStorageRef(String storageRef) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<StorageHold> findByContactEmail(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<StorageHold> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageHold> findByInsuredName(String insuredName) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageHold> findByContactEmail2(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByContactEmail3(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByStorageRef2(String storageRef) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageHold> findByContactEmail4(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByStorageRef3(String storageRef) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageHold> findByContactEmail5(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByTreatyRef(String treatyRef) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageHold> findByContactEmail6(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByHoldNo3(String holdNo) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<StorageHold> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageHold> findByInsuredName2(String insuredName) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageHold> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByContactEmail7(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByHoldNo4(String holdNo) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<StorageHold> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageHold> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageHold> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageHold> findByInsuredName3(String insuredName) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageHold> findByContactEmail8(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageHold> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageHold> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByStorageRef4(String storageRef) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageHold> findByContactEmail9(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByContactEmail10(String contactEmail) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageHold> findByInsuredName4(String insuredName) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageHold> findByInsuredName5(String insuredName) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageHold> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageHold> findByHoldNo5(String holdNo) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<StorageHold> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageHold> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, STORAGE_REF, NET_AMOUNT, CONTACT_EMAIL, TREATY_REF FROM QNM.STORAGE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

}
