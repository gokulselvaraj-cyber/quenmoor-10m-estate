/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullLedgerMapper - generated from the policy administration domain model; maintained by hand since 2024-01-03.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts hull ledger for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2001-05-24
 */
@Component
public class HullLedgerMapper {

    public HullLedgerDto toDto(HullLedger source) {
        HullLedgerDto dto = new HullLedgerDto();
        dto.setLedgerNo(source.getLedgerNo());
        dto.setHullRef(source.getHullRef());
        dto.setRemarks(source.getRemarks());
        dto.setSumInsured(source.getSumInsured());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setNetAmount(source.getNetAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setLineCount(source.getLineCount());
        dto.setPriority(source.getPriority());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public HullLedger toEntity(HullLedgerDto dto) {
        HullLedger entity = new HullLedger();
        entity.setLedgerNo(dto.getLedgerNo());
        entity.setHullRef(dto.getHullRef());
        entity.setRemarks(dto.getRemarks());
        entity.setSumInsured(dto.getSumInsured());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setLineCount(dto.getLineCount());
        entity.setPriority(dto.getPriority());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Hull ledger allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLedgerWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Hull ledger reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLedgerWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Hull ledger re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLedgerWithinLimit(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull ledger flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLedgerWithinAuthority2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
