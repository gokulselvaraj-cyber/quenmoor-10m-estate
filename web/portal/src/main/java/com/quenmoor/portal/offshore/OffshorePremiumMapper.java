/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePremiumMapper - generated from the policy administration domain model; maintained by hand since 2001-09-16.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads offshore premium for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-02-13
 */
@Component
public class OffshorePremiumMapper {

    public OffshorePremiumDto toDto(OffshorePremium source) {
        OffshorePremiumDto dto = new OffshorePremiumDto();
        dto.setPremiumNo(source.getPremiumNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setContactEmail(source.getContactEmail());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRatePct(source.getRatePct());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setQuantity(source.getQuantity());
        return dto;
    }

    public OffshorePremium toEntity(OffshorePremiumDto dto) {
        OffshorePremium entity = new OffshorePremium();
        entity.setPremiumNo(dto.getPremiumNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setContactEmail(dto.getContactEmail());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRatePct(dto.getRatePct());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setQuantity(dto.getQuantity());
        return entity;
    }

    /**
     * Offshore premium approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePremiumWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore premium reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePremiumWithinLimit(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore premium loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePremiumWithinAuthority2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
