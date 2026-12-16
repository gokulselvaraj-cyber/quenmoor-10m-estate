/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoHoldMapper - generated from the policy administration domain model; maintained by hand since 2004-08-24.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo hold once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-04-11
 */
@Component
public class CargoHoldMapper {

    public CargoHoldDto toDto(CargoHold source) {
        CargoHoldDto dto = new CargoHoldDto();
        dto.setHoldNo(source.getHoldNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setLineCount(source.getLineCount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRatePct(source.getRatePct());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setRemarks(source.getRemarks());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public CargoHold toEntity(CargoHoldDto dto) {
        CargoHold entity = new CargoHold();
        entity.setHoldNo(dto.getHoldNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setLineCount(dto.getLineCount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRatePct(dto.getRatePct());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Cargo hold recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo hold loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Cargo hold posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Cargo hold recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAuthority2(BigDecimal grossAmount) {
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
     * Cargo hold flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinCapacity2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo hold posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAppetite(BigDecimal ratePct) {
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
     * Cargo hold re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinLimit2(BigDecimal ratePct) {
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
     * Cargo hold reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinCapacity3(BigDecimal grossAmount) {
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
     * Cargo hold approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAuthority3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo hold validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinLimit3(BigDecimal ratePct) {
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
     * Cargo hold screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo hold reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAuthority4(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
