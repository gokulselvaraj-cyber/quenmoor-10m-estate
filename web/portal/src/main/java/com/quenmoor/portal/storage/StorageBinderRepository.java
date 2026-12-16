/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageBinderRepository - generated from the policy administration domain model; maintained by hand since 2024-02-06.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads storage binder before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1996-10-15
 */
@Repository
public class StorageBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageBinder> MAPPER = (rs, row) -> {
        StorageBinder entity = new StorageBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public StorageBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageBinder> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageBinder> findByStorageRef(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageBinder> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageBinder> findByVesselName(String vesselName) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageBinder> findByStorageRef2(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByCargoClass(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageBinder> findByRemarks(String remarks) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageBinder> findByCargoClass2(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageBinder> findByContactEmail(String contactEmail) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageBinder> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageBinder> findByContactEmail2(String contactEmail) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageBinder> findByRemarks2(String remarks) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageBinder> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBinder> findByPerilCode(String perilCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageBinder> findByVesselName2(String vesselName) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageBinder> findByStorageRef3(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<StorageBinder> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageBinder> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageBinder> findByPerilCode2(String perilCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageBinder> findByContactEmail3(String contactEmail) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageBinder> findByPerilCode3(String perilCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageBinder> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageBinder> findByLineCount(int lineCount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBinder> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageBinder> findByCargoClass3(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByRemarks3(String remarks) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageBinder> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageBinder> findByPerilCode4(String perilCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageBinder> findByBinderNo2(String binderNo) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<StorageBinder> findByStorageRef4(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByBinderNo3(String binderNo) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<StorageBinder> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageBinder> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageBinder> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageBinder> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageBinder> findByStorageRef5(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByPerilCode5(String perilCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageBinder> findByStorageRef6(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByLineCount2(int lineCount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBinder> findByBinderNo4(String binderNo) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<StorageBinder> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageBinder> findByCargoClass4(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByStorageRef7(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageBinder> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageBinder> findByLineCount3(int lineCount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StorageBinder> findByRemarks4(String remarks) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageBinder> findByBinderNo5(String binderNo) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<StorageBinder> findByContactEmail4(String contactEmail) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageBinder> findByStorageRef8(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByCargoClass5(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByVesselName3(String vesselName) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageBinder> findByCargoClass6(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageBinder> findByStorageRef9(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByStorageRef10(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByStorageRef11(String storageRef) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageBinder> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageBinder> findByBinderNo6(String binderNo) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<StorageBinder> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageBinder> findByPerilCode6(String perilCode) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageBinder> findByContactEmail5(String contactEmail) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageBinder> findByCargoClass7(String cargoClass) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageBinder> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageBinder> findByContactEmail6(String contactEmail) {
        String sql = "SELECT BINDER_NO, STORAGE_REF, CANCELLED_FLAG, PERIL_CODE, LIEN_FLAG FROM QNM.STORAGE_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
