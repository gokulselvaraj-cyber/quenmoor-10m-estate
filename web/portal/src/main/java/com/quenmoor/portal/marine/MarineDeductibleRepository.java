/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2011-09-20.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on marine deductible once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2010-09-26
 */
@Repository
public class MarineDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineDeductible> MAPPER = (rs, row) -> {
        MarineDeductible entity = new MarineDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public MarineDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineDeductible> findByInsuredName(String insuredName) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineDeductible> findByStatusCode(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findByCreatedBy(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDeductible> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDeductible> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineDeductible> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDeductible> findByCreatedBy2(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDeductible> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineDeductible> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineDeductible> findByMarineRef(String marineRef) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDeductible> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineDeductible> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineDeductible> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineDeductible> findByDeductibleNo(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<MarineDeductible> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineDeductible> findByStatusCode2(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findByStatusCode3(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findByLineCount(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineDeductible> findByDeductibleNo2(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<MarineDeductible> findByStatusCode4(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineDeductible> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineDeductible> findByMarineRef2(String marineRef) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDeductible> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findByLineCount2(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineDeductible> findByCreatedBy3(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDeductible> findByPriority(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDeductible> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineDeductible> findByDeductibleNo3(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<MarineDeductible> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineDeductible> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineDeductible> findByCreatedBy4(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDeductible> findByDeductibleNo4(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<MarineDeductible> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineDeductible> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findByDeductibleNo5(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<MarineDeductible> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDeductible> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findByMarineRef3(String marineRef) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDeductible> findByPriority2(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDeductible> findByStatusCode5(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findByPriority3(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineDeductible> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineDeductible> findByMarineRef4(String marineRef) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDeductible> findByMarineRef5(String marineRef) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineDeductible> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineDeductible> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineDeductible> findByInsuredName2(String insuredName) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineDeductible> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineDeductible> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineDeductible> findByInsuredName3(String insuredName) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineDeductible> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineDeductible> findByStatusCode6(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineDeductible> findByCreatedBy5(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineDeductible> findByStatusCode7(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineDeductible> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineDeductible> findByInsuredName4(String insuredName) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineDeductible> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDeductible> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineDeductible> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineDeductible> findByStatusCode8(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineDeductible> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM QNM.MARINE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
