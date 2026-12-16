/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRecoveryMapper - generated from the policy administration domain model; maintained by hand since 2010-07-22.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches offshore recovery for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1994-09-21
 */
@Component
public class OffshoreRecoveryMapper {

    public OffshoreRecoveryDto toDto(OffshoreRecovery source) {
        OffshoreRecoveryDto dto = new OffshoreRecoveryDto();
        dto.setRecoveryNo(source.getRecoveryNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setContainerCount(source.getContainerCount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setPerilCode(source.getPerilCode());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCargoClass(source.getCargoClass());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setQuantity(source.getQuantity());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public OffshoreRecovery toEntity(OffshoreRecoveryDto dto) {
        OffshoreRecovery entity = new OffshoreRecovery();
        entity.setRecoveryNo(dto.getRecoveryNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setContainerCount(dto.getContainerCount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCargoClass(dto.getCargoClass());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setQuantity(dto.getQuantity());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Offshore recovery extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinCapacity(BigDecimal ratePct) {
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
     * Offshore recovery reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore recovery allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore recovery allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAppetite(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinCapacity3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore recovery approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAppetite2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore recovery flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinCapacity4(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAuthority2(BigDecimal sumInsured) {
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
     * Offshore recovery posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAppetite3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore recovery enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAuthority3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAuthority4(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore recovery reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinCapacity5(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAppetite4(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore recovery reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAuthority5(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore recovery posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinLimit2(BigDecimal ratePct) {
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
     * Offshore recovery screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore recovery reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinCapacity6(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore recovery reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRecoveryWithinAuthority6(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
