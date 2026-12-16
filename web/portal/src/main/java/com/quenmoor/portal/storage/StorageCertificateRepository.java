/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCertificateRepository - generated from the policy administration domain model; maintained by hand since 2017-05-23.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates storage certificate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2005-05-20
 */
@Repository
public class StorageCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageCertificate> MAPPER = (rs, row) -> {
        StorageCertificate entity = new StorageCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public StorageCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageCertificate> findByPerilCode(String perilCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCertificate> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageCertificate> findByContactEmail(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByStatusCode(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByStatusCode2(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCertificate> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageCertificate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCertificate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageCertificate> findByStorageRef(String storageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCertificate> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageCertificate> findByPerilCode2(String perilCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCertificate> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageCertificate> findByStatusCode3(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCertificate> findByCertificateNo3(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByCertificateNo4(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCertificate> findByStatusCode4(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByPerilCode3(String perilCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCertificate> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageCertificate> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findByCertificateNo5(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findByPerilCode4(String perilCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCertificate> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageCertificate> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageCertificate> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageCertificate> findByCertificateNo6(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findByStatusCode5(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByStorageRef2(String storageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCertificate> findByStorageRef3(String storageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCertificate> findByStorageRef4(String storageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCertificate> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageCertificate> findByStatusCode6(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByPerilCode5(String perilCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCertificate> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCertificate> findByStatusCode7(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageCertificate> findByPerilCode6(String perilCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCertificate> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findByStorageRef5(String storageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCertificate> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<StorageCertificate> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageCertificate> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findByStatusCode8(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCertificate> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageCertificate> findByCertificateNo7(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<StorageCertificate> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, STORAGE_REF, CONTACT_EMAIL, SUM_INSURED, CANCELLED_FLAG FROM QNM.STORAGE_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
