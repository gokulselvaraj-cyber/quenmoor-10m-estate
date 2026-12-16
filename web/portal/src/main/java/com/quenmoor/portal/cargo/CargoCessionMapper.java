/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCessionMapper - generated from the policy administration domain model; maintained by hand since 2022-09-20.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates cargo cession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2010-03-09
 */
@Component
public class CargoCessionMapper {

    public CargoCessionDto toDto(CargoCession source) {
        CargoCessionDto dto = new CargoCessionDto();
        dto.setCessionNo(source.getCessionNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setPriority(source.getPriority());
        dto.setCountryCode(source.getCountryCode());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setQuantity(source.getQuantity());
        dto.setNetAmount(source.getNetAmount());
        dto.setRatePct(source.getRatePct());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setRemarks(source.getRemarks());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        return dto;
    }

    public CargoCession toEntity(CargoCessionDto dto) {
        CargoCession entity = new CargoCession();
        entity.setCessionNo(dto.getCessionNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setPriority(dto.getPriority());
        entity.setCountryCode(dto.getCountryCode());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setQuantity(dto.getQuantity());
        entity.setNetAmount(dto.getNetAmount());
        entity.setRatePct(dto.getRatePct());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        return entity;
    }

    /**
     * Cargo cession reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCessionWithinTolerance(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Cargo cession flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCessionWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Cargo cession allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCessionWithinTolerance3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo cession reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCessionWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
