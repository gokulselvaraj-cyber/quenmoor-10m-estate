/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPaymentRepository - generated from the policy administration domain model; maintained by hand since 2024-02-14.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates fleet payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-06-20
 */
@Repository
public class FleetPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetPayment> MAPPER = (rs, row) -> {
        FleetPayment entity = new FleetPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public FleetPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<FleetPayment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPayment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByFleetRef(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetPayment> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPayment> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<FleetPayment> findByCargoClass(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByContainerCount(int containerCount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetPayment> findByFleetRef2(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPayment> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPayment> findByPaymentNo3(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<FleetPayment> findByContainerCount2(int containerCount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetPayment> findByFleetRef3(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByPerilCode(String perilCode) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPayment> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetPayment> findByFleetRef4(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetPayment> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPayment> findByCargoClass5(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPayment> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByCargoClass6(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByContainerCount3(int containerCount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetPayment> findByContainerCount4(int containerCount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetPayment> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPayment> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetPayment> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPayment> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByFleetRef5(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByCargoClass7(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByCargoClass8(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByCargoClass9(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByPerilCode2(String perilCode) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPayment> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPayment> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetPayment> findByPaymentNo4(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<FleetPayment> findByFleetRef6(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByCargoClass10(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPayment> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByPerilCode3(String perilCode) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPayment> findByLineCount(int lineCount) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetPayment> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetPayment> findByFleetRef7(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPayment> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPayment> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPayment> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetPayment> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPayment> findByFleetRef8(String fleetRef) {
        String sql = "SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, PERIL_CODE FROM QNM.FLEET_PAYMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

}
