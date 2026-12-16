/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerVoyageRepository - generated from the policy administration domain model; maintained by hand since 1997-10-16.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads broker voyage when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2015-10-06
 */
@Repository
public class BrokerVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerVoyage> MAPPER = (rs, row) -> {
        BrokerVoyage entity = new BrokerVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public BrokerVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerVoyage> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<BrokerVoyage> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVoyage> findByRemarks(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByContactEmail(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByLineCount(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByLineCount2(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByLineCount3(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByLineCount4(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<BrokerVoyage> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerVoyage> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerVoyage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerVoyage> findByRemarks2(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerVoyage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerVoyage> findByLineCount5(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByLineCount6(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByRemarks3(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerVoyage> findByContactEmail4(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByRemarks4(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByRemarks5(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByVoyageNo3(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<BrokerVoyage> findByRemarks6(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByLineCount7(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByRemarks7(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByVoyageNo4(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<BrokerVoyage> findByContactEmail5(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVoyage> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerVoyage> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVoyage> findByRemarks8(String remarks) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerVoyage> findByContactEmail6(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerVoyage> findByVoyageNo5(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<BrokerVoyage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerVoyage> findByContactEmail7(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVoyage> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVoyage> findByLineCount8(int lineCount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerVoyage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerVoyage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerVoyage> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerVoyage> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerVoyage> findByTreatyRef10(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.BROKER_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
