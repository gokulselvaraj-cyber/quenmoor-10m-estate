/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceVoyageRepository - generated from the policy administration domain model; maintained by hand since 2012-04-13.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags reinsurance voyage for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1997-07-15
 */
@Repository
public class ReinsuranceVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceVoyage> MAPPER = (rs, row) -> {
        ReinsuranceVoyage entity = new ReinsuranceVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public ReinsuranceVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceVoyage> findByContainerCount(int containerCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceVoyage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceVoyage> findByContainerCount2(int containerCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceVoyage> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceVoyage> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceVoyage> findByLineCount(int lineCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<ReinsuranceVoyage> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceVoyage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceVoyage> findByCargoClass(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceVoyage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceVoyage> findByContainerCount3(int containerCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceVoyage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceVoyage> findByContainerCount4(int containerCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceVoyage> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceVoyage> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceVoyage> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceVoyage> findByContainerCount5(int containerCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<ReinsuranceVoyage> findByCargoClass2(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceVoyage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceVoyage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByLineCount2(int lineCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceVoyage> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceVoyage> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceVoyage> findByContainerCount6(int containerCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceVoyage> findByLineCount3(int lineCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceVoyage> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceVoyage> findByLineCount4(int lineCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceVoyage> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByCargoClass3(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceVoyage> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVoyage> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceVoyage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceVoyage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceVoyage> findByLineCount5(int lineCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceVoyage> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceVoyage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceVoyage> findByLineCount6(int lineCount) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceVoyage> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceVoyage> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT VOYAGE_NO, REINSURANCE_REF, CREATED_TS, PORT_OF_LOADING, EXPIRY_DATE FROM QNM.REINSURANCE_VOYAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
