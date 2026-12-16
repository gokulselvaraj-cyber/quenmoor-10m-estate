/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineManifestRepository - generated from the policy administration domain model; maintained by hand since 2002-08-15.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates marine manifest for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2005-09-23
 */
@Repository
public class MarineManifestRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineManifest> MAPPER = (rs, row) -> {
        MarineManifest entity = new MarineManifest();
        entity.setManifestNo(rs.getString("MANIFEST_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public MarineManifestRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineManifest> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByMarineRef(String marineRef) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineManifest> findByBrokerRef(String brokerRef) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineManifest> findByCargoClass(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineManifest> findByContainerCount(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByRemarks(String remarks) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineManifest> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineManifest> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByContainerCount2(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findByRemarks2(String remarks) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineManifest> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByManifestNo(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<MarineManifest> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByManifestNo2(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<MarineManifest> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineManifest> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineManifest> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByManifestNo3(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<MarineManifest> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByMarineRef2(String marineRef) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineManifest> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByManifestNo4(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<MarineManifest> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByMarineRef3(String marineRef) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineManifest> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByContainerCount3(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineManifest> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineManifest> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineManifest> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineManifest> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByContainerCount4(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findByManifestNo5(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<MarineManifest> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineManifest> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineManifest> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByManifestNo6(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<MarineManifest> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByRemarks3(String remarks) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineManifest> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByContainerCount5(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineManifest> findByContainerCount6(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineManifest> findByRemarks4(String remarks) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineManifest> findByContainerCount7(int containerCount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineManifest> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineManifest> findByRemarks5(String remarks) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineManifest> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineManifest> findByCargoClass2(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineManifest> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineManifest> findByRemarks6(String remarks) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineManifest> findByCargoClass3(String cargoClass) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineManifest> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, MARINE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.MARINE_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
