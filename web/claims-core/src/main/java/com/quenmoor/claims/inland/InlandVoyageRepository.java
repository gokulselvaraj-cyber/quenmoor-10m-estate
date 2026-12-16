/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandVoyageRepository - generated from the policy administration domain model; maintained by hand since 1999-02-08.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens inland voyage once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2008-02-07
 */
@Repository
public class InlandVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandVoyage> MAPPER = (rs, row) -> {
        InlandVoyage entity = new InlandVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public InlandVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandVoyage> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findByLineCount(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findByLineCount2(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByLineCount3(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandVoyage> findByInlandRef(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByLineCount4(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findByRemarks(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByInlandRef2(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByVoyageNo3(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByInlandRef3(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByVoyageNo4(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByInlandRef4(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByRemarks2(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByVoyageNo5(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandVoyage> findByRemarks3(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandVoyage> findByRemarks4(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByInlandRef5(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByInlandRef6(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByRemarks5(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByRemarks6(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandVoyage> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByVoyageNo6(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByLineCount5(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandVoyage> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findByRemarks7(String remarks) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandVoyage> findByInlandRef7(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByVoyageNo7(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByTreatyRef10(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandVoyage> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandVoyage> findByLineCount6(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findByVoyageNo8(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandVoyage> findByVoyageNo9(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandVoyage> findByLineCount7(int lineCount) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandVoyage> findByPortOfLoading10(String portOfLoading) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandVoyage> findByVoyageNo10(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByInlandRef8(String inlandRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandVoyage> findByVoyageNo11(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<InlandVoyage> findByTreatyRef11(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, INLAND_REF, NET_AMOUNT, CANCELLED_FLAG, REMARKS FROM QNM.INLAND_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
