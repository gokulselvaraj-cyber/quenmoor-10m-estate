/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDepotRepository - generated from the policy administration domain model; maintained by hand since 2006-11-14.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates fleet depot so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2020-02-16
 */
@Repository
public class FleetDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetDepot> MAPPER = (rs, row) -> {
        FleetDepot entity = new FleetDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public FleetDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetDepot> findByRemarks(String remarks) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetDepot> findByContainerCount(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByFleetRef(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByContainerCount2(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByFleetRef2(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByInsuredName(String insuredName) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<FleetDepot> findByContainerCount3(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByFleetRef3(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetDepot> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetDepot> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDepot> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetDepot> findByDepotNo2(String depotNo) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<FleetDepot> findByInsuredName2(String insuredName) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetDepot> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetDepot> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetDepot> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetDepot> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetDepot> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetDepot> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDepot> findByRemarks2(String remarks) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetDepot> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByFleetRef4(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetDepot> findByFleetRef5(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByContainerCount4(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetDepot> findByFleetRef6(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDepot> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetDepot> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetDepot> findByFleetRef7(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetDepot> findByInsuredName3(String insuredName) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetDepot> findByDepotNo3(String depotNo) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<FleetDepot> findByFleetRef8(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByContainerCount5(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetDepot> findByDepotNo4(String depotNo) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<FleetDepot> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDepot> findByDepotNo5(String depotNo) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<FleetDepot> findByRemarks3(String remarks) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetDepot> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetDepot> findByContainerCount6(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByContainerCount7(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDepot> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetDepot> findByInsuredName4(String insuredName) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetDepot> findByFleetRef9(String fleetRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDepot> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetDepot> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetDepot> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetDepot> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetDepot> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetDepot> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetDepot> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDepot> findByContainerCount8(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetDepot> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetDepot> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDepot> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDepot> findByContainerCount9(int containerCount) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetDepot> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetDepot> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, FLEET_REF, INSURED_NAME, TAX_AMOUNT, REMARKS FROM QNM.FLEET_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
