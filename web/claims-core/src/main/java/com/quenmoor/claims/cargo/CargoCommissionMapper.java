/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCommissionMapper - generated from the policy administration domain model; maintained by hand since 1996-08-18.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on cargo commission for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2015-12-02
 */
@Component
public class CargoCommissionMapper {

    public CargoCommissionDto toDto(CargoCommission source) {
        CargoCommissionDto dto = new CargoCommissionDto();
        dto.setCommissionNo(source.getCommissionNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVesselName(source.getVesselName());
        dto.setPerilCode(source.getPerilCode());
        dto.setRatePct(source.getRatePct());
        dto.setContainerCount(source.getContainerCount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setQuantity(source.getQuantity());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public CargoCommission toEntity(CargoCommissionDto dto) {
        CargoCommission entity = new CargoCommission();
        entity.setCommissionNo(dto.getCommissionNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVesselName(dto.getVesselName());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRatePct(dto.getRatePct());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setQuantity(dto.getQuantity());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Cargo commission flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo commission reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinAuthority(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo commission enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinAppetite(BigDecimal ratePct) {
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
     * Cargo commission screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinAppetite2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo commission allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinTolerance(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo commission reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinLimit(BigDecimal ratePct) {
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
     * Cargo commission recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinLimit2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo commission approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinCapacity2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo commission screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinCapacity3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo commission reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinAppetite3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo commission recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinLimit3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo commission recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo commission screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinCapacity4(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo commission flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinAuthority3(BigDecimal ratePct) {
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
     * Cargo commission recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCommissionWithinCapacity5(BigDecimal deductibleAmount) {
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
