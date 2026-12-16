/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCommissionRepository - generated from the policy administration domain model; maintained by hand since 2000-05-22.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates cargo commission for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2018-09-05
 */
@Repository
public class CargoCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCommission> MAPPER = (rs, row) -> {
        CargoCommission entity = new CargoCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public CargoCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCommission> findByPerilCode(String perilCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCommission> findByVesselName(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByQuantity(int quantity) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCommission> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCommission> findByPerilCode2(String perilCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCommission> findByPerilCode3(String perilCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCommission> findByContainerCount(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<CargoCommission> findByContainerCount2(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByCommissionNo2(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<CargoCommission> findByInsuredName(String insuredName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCommission> findByCountryCode(String countryCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCommission> findByPerilCode4(String perilCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCommission> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByContainerCount3(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByCommissionNo3(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<CargoCommission> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCommission> findByContainerCount4(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByPerilCode5(String perilCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCommission> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByContainerCount5(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByInsuredName2(String insuredName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCommission> findByCargoRef(String cargoRef) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCommission> findByCountryCode2(String countryCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCommission> findByInsuredName3(String insuredName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCommission> findByVesselName2(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByCargoRef2(String cargoRef) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCommission> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCommission> findByContainerCount6(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByQuantity2(int quantity) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCommission> findByQuantity3(int quantity) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCommission> findByVesselName3(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCommission> findByCountryCode3(String countryCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCommission> findByVesselName4(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByInsuredName4(String insuredName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCommission> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCommission> findByCountryCode4(String countryCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCommission> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCommission> findByVesselName5(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByQuantity4(int quantity) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCommission> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCommission> findByQuantity5(int quantity) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCommission> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCommission> findByContainerCount7(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByVesselName6(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCommission> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCommission> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCommission> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCommission> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoCommission> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByInsuredName5(String insuredName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCommission> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByVesselName7(String vesselName) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCommission> findByContainerCount8(int containerCount) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCommission> findByQuantity6(int quantity) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCommission> findByPerilCode6(String perilCode) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoCommission> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCommission> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCommission> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT COMMISSION_NO, CARGO_REF, INSURED_NAME, EXPIRY_DATE, VESSEL_NAME FROM QNM.CARGO_COMMISSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
