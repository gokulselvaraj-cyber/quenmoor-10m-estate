/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAdjusterRepository - generated from the policy administration domain model; maintained by hand since 2010-10-23.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads fleet adjuster when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1995-09-02
 */
@Repository
public class FleetAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetAdjuster> MAPPER = (rs, row) -> {
        FleetAdjuster entity = new FleetAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public FleetAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetAdjuster> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetAdjuster> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetAdjuster> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAdjuster> findByContactEmail(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<FleetAdjuster> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAdjuster> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetAdjuster> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetAdjuster> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetAdjuster> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAdjuster> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetAdjuster> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetAdjuster> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetAdjuster> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAdjuster> findByFleetRef(String fleetRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetAdjuster> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAdjuster> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAdjuster> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetAdjuster> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetAdjuster> findByAdjusterNo2(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<FleetAdjuster> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetAdjuster> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAdjuster> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetAdjuster> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetAdjuster> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetAdjuster> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetAdjuster> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetAdjuster> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetAdjuster> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAdjuster> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetAdjuster> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetAdjuster> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetAdjuster> findByContactEmail4(String contactEmail) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetAdjuster> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetAdjuster> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetAdjuster> findByAdjusterNo3(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<FleetAdjuster> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetAdjuster> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetAdjuster> findByFleetRef2(String fleetRef) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetAdjuster> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, FLEET_REF, LIEN_FLAG, GROSS_AMOUNT, RESERVE_AMOUNT FROM QNM.FLEET_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
