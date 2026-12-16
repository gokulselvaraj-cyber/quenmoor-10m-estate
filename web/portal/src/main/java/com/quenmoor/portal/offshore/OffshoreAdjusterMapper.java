/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAdjusterMapper - generated from the policy administration domain model; maintained by hand since 2024-12-15.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates offshore adjuster for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2000-11-26
 */
@Component
public class OffshoreAdjusterMapper {

    public OffshoreAdjusterDto toDto(OffshoreAdjuster source) {
        OffshoreAdjusterDto dto = new OffshoreAdjusterDto();
        dto.setAdjusterNo(source.getAdjusterNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setContainerCount(source.getContainerCount());
        dto.setCargoClass(source.getCargoClass());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setQuantity(source.getQuantity());
        dto.setPriority(source.getPriority());
        dto.setContactEmail(source.getContactEmail());
        return dto;
    }

    public OffshoreAdjuster toEntity(OffshoreAdjusterDto dto) {
        OffshoreAdjuster entity = new OffshoreAdjuster();
        entity.setAdjusterNo(dto.getAdjusterNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setPriority(dto.getPriority());
        entity.setContactEmail(dto.getContactEmail());
        return entity;
    }

    /**
     * Offshore adjuster loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore adjuster loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinAppetite(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore adjuster reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore adjuster recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinAppetite2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore adjuster reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore adjuster archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore adjuster screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinAppetite3(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore adjuster extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore adjuster reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit4(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore adjuster recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit5(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore adjuster reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit6(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore adjuster extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore adjuster enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinCapacity3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore adjuster re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAdjusterWithinLimit7(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
