/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSlipRepository - generated from the policy administration domain model; maintained by hand since 1998-03-13.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts inland slip for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-12-01
 */
@Repository
public class InlandSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandSlip> MAPPER = (rs, row) -> {
        InlandSlip entity = new InlandSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public InlandSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandSlip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandSlip> findByContactEmail(String contactEmail) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandSlip> findByInsuredName(String insuredName) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSlip> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<InlandSlip> findByCountryCode(String countryCode) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandSlip> findByInsuredName2(String insuredName) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<InlandSlip> findByCountryCode2(String countryCode) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandSlip> findByInlandRef(String inlandRef) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSlip> findByCountryCode3(String countryCode) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandSlip> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandSlip> findByInsuredName3(String insuredName) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSlip> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandSlip> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandSlip> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSlip> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandSlip> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<InlandSlip> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, INLAND_REF, TAX_AMOUNT, NET_AMOUNT, CARGO_CLASS FROM QNM.INLAND_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
