/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoInspectionRepository - generated from the policy administration domain model; maintained by hand since 2021-02-18.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates cargo inspection once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2021-02-05
 */
@Repository
public class CargoInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoInspection> MAPPER = (rs, row) -> {
        CargoInspection entity = new CargoInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public CargoInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoInspection> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInspection> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<CargoInspection> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoInspection> findByCargoRef(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoInspection> findByStatusCode(String statusCode) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoInspection> findByQuantity(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByContainerCount(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoInspection> findByQuantity2(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByCargoRef2(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoInspection> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoInspection> findByVesselName(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<CargoInspection> findByQuantity3(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoInspection> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoInspection> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInspection> findByCargoRef3(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInspection> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoInspection> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoInspection> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInspection> findByQuantity4(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByCargoRef4(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoInspection> findByVesselName2(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoInspection> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInspection> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoInspection> findByQuantity5(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<CargoInspection> findByCargoRef5(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoInspection> findByQuantity6(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByVesselName3(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByQuantity7(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInspection> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoInspection> findByCargoRef6(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByContainerCount5(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoInspection> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoInspection> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInspection> findByVesselName4(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByVesselName5(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInspection> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInspection> findByCargoRef7(String cargoRef) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInspection> findByContainerCount6(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoInspection> findByVesselName6(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByQuantity8(int quantity) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoInspection> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoInspection> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoInspection> findByInspectionNo4(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<CargoInspection> findByVesselName7(String vesselName) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInspection> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoInspection> findByContainerCount7(int containerCount) {
        String sql = "SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.CARGO_INSPECTION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
