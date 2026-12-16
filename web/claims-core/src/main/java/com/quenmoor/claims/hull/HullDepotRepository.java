/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullDepotRepository - generated from the policy administration domain model; maintained by hand since 2006-06-14.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull depot so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-01-27
 */
@Repository
public class HullDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullDepot> MAPPER = (rs, row) -> {
        HullDepot entity = new HullDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public HullDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullDepot> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullDepot> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullDepot> findByQuantity(int quantity) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<HullDepot> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullDepot> findByDepotNo2(String depotNo) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<HullDepot> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDepot> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullDepot> findByHullRef(String hullRef) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullDepot> findByRemarks(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByContactEmail(String contactEmail) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullDepot> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDepot> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullDepot> findByHullRef2(String hullRef) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullDepot> findByContactEmail2(String contactEmail) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullDepot> findByQuantity2(int quantity) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullDepot> findByRemarks2(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByPerilCode(String perilCode) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullDepot> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullDepot> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDepot> findByRemarks3(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByContactEmail3(String contactEmail) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullDepot> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDepot> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullDepot> findByRemarks4(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByRemarks5(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullDepot> findByRemarks6(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByDepotNo3(String depotNo) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<HullDepot> findByHullRef3(String hullRef) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullDepot> findByContactEmail4(String contactEmail) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullDepot> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullDepot> findByDepotNo4(String depotNo) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<HullDepot> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullDepot> findByQuantity3(int quantity) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullDepot> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullDepot> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullDepot> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullDepot> findByHullRef4(String hullRef) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullDepot> findByContactEmail5(String contactEmail) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullDepot> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullDepot> findByPerilCode2(String perilCode) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullDepot> findByDepotNo5(String depotNo) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<HullDepot> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullDepot> findByRemarks7(String remarks) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullDepot> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT DEPOT_NO, HULL_REF, PORT_OF_DISCHARGE, REMARKS, QUANTITY FROM QNM.HULL_DEPOT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
