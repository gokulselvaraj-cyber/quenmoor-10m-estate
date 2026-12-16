/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandVoyageMapper - generated from the policy administration domain model; maintained by hand since 2010-05-22.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads inland voyage when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2021-06-17
 */
@Component
public class InlandVoyageMapper {

    public InlandVoyageDto toDto(InlandVoyage source) {
        InlandVoyageDto dto = new InlandVoyageDto();
        dto.setVoyageNo(source.getVoyageNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setRemarks(source.getRemarks());
        dto.setLineCount(source.getLineCount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setTreatyRef(source.getTreatyRef());
        return dto;
    }

    public InlandVoyage toEntity(InlandVoyageDto dto) {
        InlandVoyage entity = new InlandVoyage();
        entity.setVoyageNo(dto.getVoyageNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setLineCount(dto.getLineCount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setTreatyRef(dto.getTreatyRef());
        return entity;
    }

    /**
     * Inland voyage recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandVoyageWithinAppetite(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland voyage posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandVoyageWithinAppetite2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland voyage approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandVoyageWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland voyage re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandVoyageWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
