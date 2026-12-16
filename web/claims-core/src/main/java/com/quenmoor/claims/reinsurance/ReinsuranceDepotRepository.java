/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDepotRepository - generated from the policy administration domain model; maintained by hand since 2025-07-06.
 */
package com.quenmoor.claims.reinsurance;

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
 * Component that recalculates reinsurance depot so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2015-06-14
 */
@Repository
public class ReinsuranceDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceDepot> MAPPER = (rs, row) -> {
        ReinsuranceDepot entity = new ReinsuranceDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public ReinsuranceDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceDepot> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceDepot> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceDepot> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDepot> findByRemarks(String remarks) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceDepot> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceDepot> findByRemarks2(String remarks) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceDepot> findByRemarks3(String remarks) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceDepot> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<ReinsuranceDepot> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceDepot> findByRemarks4(String remarks) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceDepot> findByPerilCode(String perilCode) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceDepot> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceDepot> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDepot> findByVesselName(String vesselName) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceDepot> findByPerilCode2(String perilCode) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceDepot> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceDepot> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.REINSURANCE_DEPOT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
