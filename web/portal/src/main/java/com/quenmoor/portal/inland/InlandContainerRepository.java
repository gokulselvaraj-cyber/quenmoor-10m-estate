/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandContainerRepository - generated from the policy administration domain model; maintained by hand since 1995-02-28.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves inland container for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-02-01
 */
@Repository
public class InlandContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandContainer> MAPPER = (rs, row) -> {
        InlandContainer entity = new InlandContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public InlandContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandContainer> findByPriority(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByInlandRef(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByInlandRef2(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByPriority2(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandContainer> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandContainer> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandContainer> findByInlandRef3(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByContainerNo3(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByCargoClass(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandContainer> findByInlandRef4(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandContainer> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandContainer> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandContainer> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByInlandRef5(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByPriority3(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByContainerNo4(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByInlandRef6(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByPriority4(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandContainer> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandContainer> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandContainer> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByVoyageRef9(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandContainer> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByContainerNo5(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandContainer> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandContainer> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByPriority5(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByContainerNo6(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByPriority6(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByCreatedTs10(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandContainer> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandContainer> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandContainer> findByPriority7(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByContainerNo7(String containerNo) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<InlandContainer> findByCreatedTs11(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByInlandRef7(String inlandRef) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandContainer> findByCreatedTs12(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByPriority8(int priority) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandContainer> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandContainer> findByCreatedTs13(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandContainer> findByCreatedTs14(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, INLAND_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS FROM QNM.INLAND_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
