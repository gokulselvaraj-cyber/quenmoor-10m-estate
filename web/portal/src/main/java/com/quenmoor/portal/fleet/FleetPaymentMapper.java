/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPaymentMapper - generated from the policy administration domain model; maintained by hand since 2005-11-24.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives fleet payment so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2003-03-06
 */
@Component
public class FleetPaymentMapper {

    public FleetPaymentDto toDto(FleetPayment source) {
        FleetPaymentDto dto = new FleetPaymentDto();
        dto.setPaymentNo(source.getPaymentNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setLineCount(source.getLineCount());
        dto.setPerilCode(source.getPerilCode());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setContainerCount(source.getContainerCount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public FleetPayment toEntity(FleetPaymentDto dto) {
        FleetPayment entity = new FleetPayment();
        entity.setPaymentNo(dto.getPaymentNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setLineCount(dto.getLineCount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setContainerCount(dto.getContainerCount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Fleet payment allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPaymentWithinAppetite(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet payment reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPaymentWithinTolerance(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet payment approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPaymentWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet payment recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPaymentWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
