/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageShipmentRepository - generated from the policy administration domain model; maintained by hand since 2016-12-14.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates storage shipment for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2004-10-11
 */
@Repository
public class StorageShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageShipment> MAPPER = (rs, row) -> {
        StorageShipment entity = new StorageShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public StorageShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageShipment> findByStorageRef(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByCountryCode(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageShipment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageShipment> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByStorageRef2(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageShipment> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageShipment> findByStorageRef3(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageShipment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findByStorageRef4(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findByStorageRef5(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<StorageShipment> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findByStorageRef6(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findByCountryCode2(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageShipment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageShipment> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageShipment> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageShipment> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findByStorageRef7(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageShipment> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageShipment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageShipment> findByShipmentNo2(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<StorageShipment> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findByShipmentNo3(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<StorageShipment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageShipment> findByShipmentNo4(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<StorageShipment> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageShipment> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageShipment> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageShipment> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByCountryCode3(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageShipment> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageShipment> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageShipment> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageShipment> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByStorageRef8(String storageRef) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageShipment> findByGrossAmount9(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageShipment> findByCountryCode4(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageShipment> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageShipment> findBySettlementDate10(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageShipment> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageShipment> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageShipment> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageShipment> findByGrossAmount10(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, STORAGE_REF, SUM_INSURED, UPDATED_TS, RESERVE_AMOUNT FROM QNM.STORAGE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
