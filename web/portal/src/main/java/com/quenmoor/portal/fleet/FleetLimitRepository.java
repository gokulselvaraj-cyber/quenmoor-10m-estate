/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLimitRepository - generated from the policy administration domain model; maintained by hand since 2021-10-28.
 */
package com.quenmoor.portal.fleet;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens fleet limit for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2022-05-19
 */
@Repository
public class FleetLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetLimit> MAPPER = (rs, row) -> {
        FleetLimit entity = new FleetLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public FleetLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetLimit> findByFleetRef(String fleetRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLimit> findByInsuredName(String insuredName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetLimit> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetLimit> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetLimit> findByCargoClass(String cargoClass) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetLimit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetLimit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByQuantity(int quantity) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLimit> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLimit> findByQuantity2(int quantity) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLimit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLimit> findByLimitNo4(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetLimit> findByFleetRef2(String fleetRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLimit> findByLimitNo5(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByVesselName(String vesselName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLimit> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetLimit> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetLimit> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetLimit> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetLimit> findByLimitNo6(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByInsuredName2(String insuredName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetLimit> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLimit> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLimit> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetLimit> findByCountryCode(String countryCode) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLimit> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetLimit> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetLimit> findByQuantity3(int quantity) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetLimit> findByCargoClass4(String cargoClass) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetLimit> findByCountryCode2(String countryCode) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLimit> findByLimitNo7(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByInsuredName3(String insuredName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetLimit> findByCountryCode3(String countryCode) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetLimit> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetLimit> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetLimit> findByCargoClass5(String cargoClass) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetLimit> findByFleetRef3(String fleetRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLimit> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetLimit> findByInsuredName4(String insuredName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetLimit> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetLimit> findByInsuredName5(String insuredName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetLimit> findByFleetRef4(String fleetRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLimit> findByFleetRef5(String fleetRef) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetLimit> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetLimit> findByLimitNo8(String limitNo) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<FleetLimit> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetLimit> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetLimit> findByVesselName2(String vesselName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetLimit> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetLimit> findByInsuredName6(String insuredName) {
        String sql = "SELECT LIMIT_NO, FLEET_REF, CARGO_CLASS, INSURED_NAME, TREATY_REF FROM QNM.FLEET_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
