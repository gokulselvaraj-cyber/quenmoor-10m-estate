/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectLineslipRepository - generated from the policy administration domain model; maintained by hand since 2007-05-28.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts project lineslip for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1995-06-23
 */
@Repository
public class ProjectLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectLineslip> MAPPER = (rs, row) -> {
        ProjectLineslip entity = new ProjectLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public ProjectLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectLineslip> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLineslip> findByQuantity(int quantity) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectLineslip> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectLineslip> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLineslip> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectLineslip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByVesselName(String vesselName) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectLineslip> findByQuantity2(int quantity) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectLineslip> findByProjectRef(String projectRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLineslip> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectLineslip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByCargoClass(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLineslip> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByQuantity3(int quantity) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectLineslip> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectLineslip> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectLineslip> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<ProjectLineslip> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLineslip> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLineslip> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<ProjectLineslip> findByVesselName2(String vesselName) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectLineslip> findByProjectRef2(String projectRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLineslip> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<ProjectLineslip> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLineslip> findByLineslipNo4(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<ProjectLineslip> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectLineslip> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectLineslip> findByVesselName3(String vesselName) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectLineslip> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLineslip> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectLineslip> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByProjectRef3(String projectRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLineslip> findByLineslipNo5(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<ProjectLineslip> findByProjectRef4(String projectRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLineslip> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectLineslip> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectLineslip> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectLineslip> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLineslip> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLineslip> findByCargoClass4(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLineslip> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLineslip> findByCargoClass5(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLineslip> findByCargoClass6(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectLineslip> findByVesselName4(String vesselName) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectLineslip> findByQuantity4(int quantity) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectLineslip> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByProjectRef5(String projectRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLineslip> findByLineslipNo6(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<ProjectLineslip> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByProjectRef6(String projectRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLineslip> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectLineslip> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLineslip> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectLineslip> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLineslip> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLineslip> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLineslip> findByBrokerRef9(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectLineslip> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, PROJECT_REF, CANCELLED_FLAG, QUANTITY, VOYAGE_REF FROM QNM.PROJECT_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
