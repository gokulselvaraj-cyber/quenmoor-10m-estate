/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreEndorsementMapper - generated from the policy administration domain model; maintained by hand since 2016-04-10.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on offshore endorsement once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2018-02-16
 */
@Component
public class OffshoreEndorsementMapper {

    public OffshoreEndorsementDto toDto(OffshoreEndorsement source) {
        OffshoreEndorsementDto dto = new OffshoreEndorsementDto();
        dto.setEndorsementNo(source.getEndorsementNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setCargoClass(source.getCargoClass());
        dto.setInsuredName(source.getInsuredName());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public OffshoreEndorsement toEntity(OffshoreEndorsementDto dto) {
        OffshoreEndorsement entity = new OffshoreEndorsement();
        entity.setEndorsementNo(dto.getEndorsementNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setInsuredName(dto.getInsuredName());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Offshore endorsement flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreEndorsementWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore endorsement approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreEndorsementWithinCapacity(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore endorsement allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreEndorsementWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore endorsement enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreEndorsementWithinTolerance2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
