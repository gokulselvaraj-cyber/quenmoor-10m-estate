/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2012-11-18.
 */
package com.quenmoor.portal.inland;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on inland surveyor for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2011-01-17
 */
@Repository
public class InlandSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandSurveyor> MAPPER = (rs, row) -> {
        InlandSurveyor entity = new InlandSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public InlandSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandSurveyor> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSurveyor> findByRemarks(String remarks) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandSurveyor> findByInsuredName(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSurveyor> findByInlandRef(String inlandRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSurveyor> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSurveyor> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSurveyor> findByInlandRef2(String inlandRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSurveyor> findByInsuredName2(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSurveyor> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSurveyor> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSurveyor> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandSurveyor> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSurveyor> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSurveyor> findByInlandRef3(String inlandRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSurveyor> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<InlandSurveyor> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSurveyor> findByInsuredName3(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSurveyor> findByRemarks2(String remarks) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandSurveyor> findByInlandRef4(String inlandRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSurveyor> findByQuantity(int quantity) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<InlandSurveyor> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSurveyor> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSurveyor> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSurveyor> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM QNM.INLAND_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
