/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRouteRepository - generated from the policy administration domain model; maintained by hand since 2005-01-01.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags cargo route for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2004-04-14
 */
@Repository
public class CargoRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoRoute> MAPPER = (rs, row) -> {
        CargoRoute entity = new CargoRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public CargoRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoRoute> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRoute> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRoute> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRoute> findByPriority(int priority) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoRoute> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoRoute> findByCargoRef(String cargoRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRoute> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRoute> findByInsuredName(String insuredName) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRoute> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRoute> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRoute> findByStatusCode(String statusCode) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoRoute> findByCargoClass(String cargoClass) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<CargoRoute> findByCargoRef2(String cargoRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRoute> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoRoute> findByCargoRef3(String cargoRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRoute> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRoute> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRoute> findByLineCount(int lineCount) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoRoute> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRoute> findByCargoRef4(String cargoRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRoute> findByInsuredName2(String insuredName) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRoute> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRoute> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRoute> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRoute> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRoute> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRoute> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<CargoRoute> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoRoute> findByPriority2(int priority) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoRoute> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRoute> findByStatusCode2(String statusCode) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoRoute> findByInsuredName3(String insuredName) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRoute> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRoute> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRoute> findByPriority3(int priority) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoRoute> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoRoute> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoRoute> findByInsuredName4(String insuredName) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRoute> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ROUTE_NO, CARGO_REF, SURVEYOR_REF, GROSS_WEIGHT_KG, LIEN_FLAG FROM QNM.CARGO_ROUTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
