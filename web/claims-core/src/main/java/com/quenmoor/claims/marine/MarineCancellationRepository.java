/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCancellationRepository - generated from the policy administration domain model; maintained by hand since 2023-03-12.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates marine cancellation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2015-12-09
 */
@Repository
public class MarineCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCancellation> MAPPER = (rs, row) -> {
        MarineCancellation entity = new MarineCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public MarineCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCancellation> findByMarineRef(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByCargoClass(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineCancellation> findByCreatedBy(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<MarineCancellation> findByInsuredName(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByMarineRef2(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCancellation> findByInsuredName2(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByInsuredName3(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineCancellation> findByMarineRef3(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByMarineRef4(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineCancellation> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCancellation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<MarineCancellation> findByInsuredName4(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCancellation> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<MarineCancellation> findByPriority(int priority) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineCancellation> findByMarineRef5(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByInsuredName5(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCancellation> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCancellation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCancellation> findByCargoClass7(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByMarineRef6(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByInsuredName6(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCancellation> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCancellation> findByInsuredName7(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineCancellation> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByInsuredName8(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCancellation> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineCancellation> findByMarineRef7(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByInsuredName9(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCancellation> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCancellation> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCancellation> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCancellation> findByCargoClass8(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineCancellation> findByMarineRef8(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByCargoClass9(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByPriority2(int priority) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineCancellation> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCancellation> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCancellation> findByPriority3(int priority) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<MarineCancellation> findByMarineRef9(String marineRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCancellation> findByCargoClass10(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCancellation> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT CANCELLATION_NO, MARINE_REF, INSURED_NAME, APPROVED_FLAG, VOYAGE_REF FROM QNM.MARINE_CANCELLATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
