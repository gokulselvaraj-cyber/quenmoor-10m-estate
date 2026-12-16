/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPerilRepository - generated from the policy administration domain model; maintained by hand since 2008-01-26.
 */
package com.quenmoor.portal.transit;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts transit peril once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-11-02
 */
@Repository
public class TransitPerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitPeril> MAPPER = (rs, row) -> {
        TransitPeril entity = new TransitPeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public TransitPerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitPeril> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByCreatedBy(String createdBy) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPeril> findByPerilCode(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByInsuredName(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPeril> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByInsuredName2(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByInsuredName3(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByCargoClass(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByInsuredName4(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByTransitRef(String transitRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPeril> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPeril> findByInsuredName5(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByPerilCode2(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByPriority(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPeril> findByPerilCode3(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPeril> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByPerilCode4(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPeril> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByPerilCode5(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<TransitPeril> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByPriority2(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPeril> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<TransitPeril> findByCargoClass5(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByCargoClass6(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByCargoClass7(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByTransitRef2(String transitRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPeril> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByCreatedBy4(String createdBy) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPeril> findByPerilNo3(String perilNo) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<TransitPeril> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByPriority3(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPeril> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByCargoClass8(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByPriority4(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPeril> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByInsuredName6(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByTransitRef3(String transitRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPeril> findByInsuredName7(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByCargoClass9(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByInsuredName8(String insuredName) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitPeril> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPeril> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByPriority5(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPeril> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByPriority6(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPeril> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPeril> findByPerilNo4(String perilNo) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<TransitPeril> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPeril> findByPerilCode6(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByCreatedBy5(String createdBy) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPeril> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPeril> findByPerilCode7(String perilCode) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitPeril> findByCargoClass10(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPeril> findByCargoClass11(String cargoClass) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPeril> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPeril> findByPriority7(int priority) {
        String sql = "SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM QNM.TRANSIT_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
