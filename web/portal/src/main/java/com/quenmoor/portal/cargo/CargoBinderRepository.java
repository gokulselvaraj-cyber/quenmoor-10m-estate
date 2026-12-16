/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoBinderRepository - generated from the policy administration domain model; maintained by hand since 2000-06-22.
 */
package com.quenmoor.portal.cargo;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses cargo binder for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1996-01-12
 */
@Repository
public class CargoBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoBinder> MAPPER = (rs, row) -> {
        CargoBinder entity = new CargoBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public CargoBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoBinder> findByStatusCode(String statusCode) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoBinder> findByCargoRef(String cargoRef) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoBinder> findByStatusCode2(String statusCode) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoBinder> findByLineCount(int lineCount) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoBinder> findByContactEmail(String contactEmail) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoBinder> findByRemarks(String remarks) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<CargoBinder> findByVoyageRef(String voyageRef) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoBinder> findByCargoRef2(String cargoRef) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoBinder> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoBinder> findByCargoRef3(String cargoRef) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoBinder> findByLineCount2(int lineCount) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoBinder> findByRemarks2(String remarks) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoBinder> findByBinderNo2(String binderNo) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<CargoBinder> findByBinderNo3(String binderNo) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<CargoBinder> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoBinder> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoBinder> findByContainerCount(int containerCount) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoBinder> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoBinder> findByBinderNo4(String binderNo) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<CargoBinder> findByContactEmail2(String contactEmail) {
        String sql = "SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM QNM.CARGO_BINDER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
