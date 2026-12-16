/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCarrierRepository - generated from the policy administration domain model; maintained by hand since 2016-09-06.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that approves reinsurance carrier when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1995-08-15
 */
@Repository
public class ReinsuranceCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceCarrier> MAPPER = (rs, row) -> {
        ReinsuranceCarrier entity = new ReinsuranceCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public ReinsuranceCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceCarrier> findByRemarks(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCarrier> findByRemarks2(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByContainerCount(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCarrier> findByCargoClass(String cargoClass) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceCarrier> findByRemarks3(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCarrier> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCarrier> findByStatusCode(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCarrier> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCarrier> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCarrier> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCarrier> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByStatusCode2(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceCarrier> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCarrier> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCarrier> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCarrier> findByStatusCode3(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByContainerCount2(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByContainerCount3(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByCarrierNo3(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCarrier> findByStatusCode4(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCarrier> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCarrier> findByContainerCount4(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCarrier> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceCarrier> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCarrier> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByCarrierNo4(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByStatusCode5(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByContainerCount5(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByRemarks4(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCarrier> findByRemarks5(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByRemarks6(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByCreatedBy(String createdBy) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCarrier> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceCarrier> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCarrier> findByCarrierNo5(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCarrier> findByStatusCode6(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCarrier> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCarrier> findByContainerCount6(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByStatusCode7(String statusCode) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCarrier> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCarrier> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCarrier> findByContainerCount7(int containerCount) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceCarrier> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCarrier> findByCarrierNo6(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceCarrier> findByRemarks7(String remarks) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceCarrier> findByCarrierNo7(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<ReinsuranceCarrier> findByCarrierNo8(String carrierNo) {
        String sql = "SELECT CARRIER_NO, REINSURANCE_REF, TREATY_REF, REMARKS, CARGO_CLASS FROM QNM.REINSURANCE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

}
