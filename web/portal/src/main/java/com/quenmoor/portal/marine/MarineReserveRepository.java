/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineReserveRepository - generated from the policy administration domain model; maintained by hand since 2001-05-06.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads marine reserve once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1996-02-16
 */
@Repository
public class MarineReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineReserve> MAPPER = (rs, row) -> {
        MarineReserve entity = new MarineReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public MarineReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<MarineReserve> findByVesselName(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByMarineRef(String marineRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReserve> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<MarineReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<MarineReserve> findByStatusCode(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByVesselName2(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReserve> findByMarineRef2(String marineRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReserve> findByVesselName3(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByVesselName4(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<MarineReserve> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReserve> findByStatusCode2(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByReserveNo5(String reserveNo) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<MarineReserve> findByStatusCode3(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByMarineRef3(String marineRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReserve> findByStatusCode4(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReserve> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReserve> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByStatusCode5(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByVesselName5(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByVesselName6(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByVesselName7(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByStatusCode6(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByMarineRef4(String marineRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReserve> findByVesselName8(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByVesselName9(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByVesselName10(String vesselName) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineReserve> findByStatusCode7(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineReserve> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReserve> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByMarineRef5(String marineRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReserve> findByMarineRef6(String marineRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReserve> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByStatusCode8(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineReserve> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReserve> findByStatusCode9(String statusCode) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReserve> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReserve> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, MARINE_REF, VESSEL_NAME, STATUS_CODE, RESERVE_AMOUNT FROM QNM.MARINE_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
