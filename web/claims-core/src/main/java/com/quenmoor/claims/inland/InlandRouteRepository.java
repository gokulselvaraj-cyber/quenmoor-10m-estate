/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRouteRepository - generated from the policy administration domain model; maintained by hand since 2009-06-07.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates inland route once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2010-08-05
 */
@Repository
public class InlandRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandRoute> MAPPER = (rs, row) -> {
        InlandRoute entity = new InlandRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public InlandRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandRoute> findByQuantity(int quantity) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandRoute> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRoute> findByInsuredName(String insuredName) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRoute> findByCountryCode(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRoute> findByCountryCode2(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRoute> findByRemarks(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<InlandRoute> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRoute> findByRemarks2(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByCountryCode3(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRoute> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRoute> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRoute> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRoute> findByStatusCode(String statusCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandRoute> findByInsuredName2(String insuredName) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRoute> findByRemarks3(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRoute> findByCargoClass(String cargoClass) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandRoute> findByInlandRef(String inlandRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRoute> findByQuantity2(int quantity) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandRoute> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRoute> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandRoute> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRoute> findByContainerCount(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByStatusCode2(String statusCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandRoute> findByInlandRef2(String inlandRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRoute> findByStatusCode3(String statusCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandRoute> findByContainerCount2(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByRemarks4(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByStatusCode4(String statusCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandRoute> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRoute> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRoute> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<InlandRoute> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRoute> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRoute> findByInlandRef3(String inlandRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRoute> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRoute> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandRoute> findByQuantity3(int quantity) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandRoute> findByQuantity4(int quantity) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandRoute> findByCountryCode4(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRoute> findByRemarks5(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRoute> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRoute> findByQuantity5(int quantity) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandRoute> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRoute> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRoute> findByStatusCode5(String statusCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandRoute> findByRemarks6(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByContainerCount3(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByInlandRef4(String inlandRef) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRoute> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRoute> findByInsuredName3(String insuredName) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRoute> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandRoute> findByInsuredName4(String insuredName) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRoute> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandRoute> findByRemarks7(String remarks) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRoute> findByCountryCode5(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<InlandRoute> findByCountryCode6(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRoute> findByInsuredName5(String insuredName) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandRoute> findByContainerCount4(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandRoute> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandRoute> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRoute> findByContainerCount5(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByContainerCount6(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByContainerCount7(int containerCount) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandRoute> findByCountryCode7(String countryCode) {
        String sql = "SELECT ROUTE_NO, INLAND_REF, INSURED_NAME, GROSS_AMOUNT, REMARKS FROM QNM.INLAND_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

}
