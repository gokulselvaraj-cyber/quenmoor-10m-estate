/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerWarrantyRepository - generated from the policy administration domain model; maintained by hand since 1995-09-14.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on broker warranty for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2013-06-04
 */
@Repository
public class BrokerWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerWarranty> MAPPER = (rs, row) -> {
        BrokerWarranty entity = new BrokerWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public BrokerWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerWarranty> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerWarranty> findByContactEmail(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerWarranty> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerWarranty> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerWarranty> findByContactEmail2(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerWarranty> findByContactEmail3(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerWarranty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerWarranty> findByVesselName(String vesselName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<BrokerWarranty> findByVesselName2(String vesselName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerWarranty> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findByContainerCount(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByContainerCount2(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerWarranty> findByInsuredName(String insuredName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerWarranty> findByInsuredName2(String insuredName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerWarranty> findByBrokerRef(String brokerRef) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerWarranty> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerWarranty> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findByContainerCount3(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerWarranty> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerWarranty> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerWarranty> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<BrokerWarranty> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerWarranty> findByContainerCount4(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByInsuredName3(String insuredName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerWarranty> findByContainerCount5(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerWarranty> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerWarranty> findByWarrantyNo3(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<BrokerWarranty> findByWarrantyNo4(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<BrokerWarranty> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerWarranty> findByInsuredName4(String insuredName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerWarranty> findByContainerCount6(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerWarranty> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerWarranty> findByContainerCount7(int containerCount) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerWarranty> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerWarranty> findByInsuredName5(String insuredName) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerWarranty> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerWarranty> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT WARRANTY_NO, BROKER_REF, INSURED_NAME, CONTAINER_COUNT, VESSEL_NAME FROM QNM.BROKER_WARRANTY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
