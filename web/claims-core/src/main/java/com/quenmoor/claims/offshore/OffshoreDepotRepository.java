/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreDepotRepository - generated from the policy administration domain model; maintained by hand since 1996-02-03.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates offshore depot when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2008-09-15
 */
@Repository
public class OffshoreDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreDepot> MAPPER = (rs, row) -> {
        OffshoreDepot entity = new OffshoreDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public OffshoreDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreDepot> findByQuantity(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByCargoClass(String cargoClass) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreDepot> findByStatusCode(String statusCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreDepot> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDepot> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByQuantity2(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByPerilCode(String perilCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDepot> findByPerilCode2(String perilCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDepot> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByLineCount(int lineCount) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDepot> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByPerilCode3(String perilCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDepot> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByQuantity3(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreDepot> findByLineCount2(int lineCount) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<OffshoreDepot> findByPerilCode4(String perilCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDepot> findByCargoClass2(String cargoClass) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreDepot> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByStatusCode2(String statusCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreDepot> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreDepot> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByStatusCode3(String statusCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreDepot> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByPortOfLoading10(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByDepotNo2(String depotNo) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<OffshoreDepot> findByDepotNo3(String depotNo) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<OffshoreDepot> findByDepotNo4(String depotNo) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<OffshoreDepot> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreDepot> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDepot> findByCargoClass3(String cargoClass) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreDepot> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDepot> findByDepotNo5(String depotNo) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<OffshoreDepot> findByCargoClass4(String cargoClass) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreDepot> findByPerilCode5(String perilCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDepot> findByPortOfLoading11(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByStatusCode4(String statusCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreDepot> findByQuantity4(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByLineCount3(int lineCount) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDepot> findByQuantity5(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByStatusCode5(String statusCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreDepot> findByStatusCode6(String statusCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreDepot> findByCargoClass5(String cargoClass) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreDepot> findByQuantity6(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByPortOfLoading12(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findByQuantity7(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByPortOfLoading13(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreDepot> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDepot> findByPerilCode6(String perilCode) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDepot> findByQuantity8(int quantity) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreDepot> findByCargoClass6(String cargoClass) {
        String sql = "SELECT DEPOT_NO, OFFSHORE_REF, SETTLEMENT_DATE, RATE_PCT, QUANTITY FROM QNM.OFFSHORE_DEPOT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
