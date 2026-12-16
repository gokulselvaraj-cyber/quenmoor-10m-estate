/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRetrocessionMapper - generated from the policy administration domain model; maintained by hand since 1994-01-10.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves liability retrocession once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2018-07-19
 */
@Component
public class LiabilityRetrocessionMapper {

    public LiabilityRetrocessionDto toDto(LiabilityRetrocession source) {
        LiabilityRetrocessionDto dto = new LiabilityRetrocessionDto();
        dto.setRetrocessionNo(source.getRetrocessionNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setSumInsured(source.getSumInsured());
        dto.setInsuredName(source.getInsuredName());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setQuantity(source.getQuantity());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setNetAmount(source.getNetAmount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setLienFlag(source.getLienFlag());
        return dto;
    }

    public LiabilityRetrocession toEntity(LiabilityRetrocessionDto dto) {
        LiabilityRetrocession entity = new LiabilityRetrocession();
        entity.setRetrocessionNo(dto.getRetrocessionNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setInsuredName(dto.getInsuredName());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setQuantity(dto.getQuantity());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setNetAmount(dto.getNetAmount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setLienFlag(dto.getLienFlag());
        return entity;
    }

    /**
     * Liability retrocession reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinAppetite(BigDecimal netAmount) {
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
     * Liability retrocession allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinLimit(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability retrocession screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability retrocession flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinLimit2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability retrocession loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinLimit3(BigDecimal grossAmount) {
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
     * Liability retrocession extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinAppetite2(BigDecimal netAmount) {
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
     * Liability retrocession reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability retrocession re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinCapacity(BigDecimal sumInsured) {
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
     * Liability retrocession allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinAppetite3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability retrocession reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinAppetite4(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability retrocession reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRetrocessionWithinLimit4(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
