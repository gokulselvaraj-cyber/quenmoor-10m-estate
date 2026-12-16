/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineManifestMapper - generated from the policy administration domain model; maintained by hand since 1996-08-18.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts marine manifest so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-05-02
 */
@Component
public class MarineManifestMapper {

    public MarineManifestDto toDto(MarineManifest source) {
        MarineManifestDto dto = new MarineManifestDto();
        dto.setManifestNo(source.getManifestNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRemarks(source.getRemarks());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setLienFlag(source.getLienFlag());
        dto.setContainerCount(source.getContainerCount());
        dto.setNetAmount(source.getNetAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        return dto;
    }

    public MarineManifest toEntity(MarineManifestDto dto) {
        MarineManifest entity = new MarineManifest();
        entity.setManifestNo(dto.getManifestNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRemarks(dto.getRemarks());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setLienFlag(dto.getLienFlag());
        entity.setContainerCount(dto.getContainerCount());
        entity.setNetAmount(dto.getNetAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        return entity;
    }

    /**
     * Marine manifest allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineManifestWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine manifest approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineManifestWithinAppetite2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine manifest archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineManifestWithinAppetite3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine manifest recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineManifestWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
