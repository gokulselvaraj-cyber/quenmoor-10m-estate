/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoExcessMapper - generated from the policy administration domain model; maintained by hand since 2019-08-13.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts cargo excess before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-06-15
 */
@Component
public class CargoExcessMapper {

    public CargoExcessDto toDto(CargoExcess source) {
        CargoExcessDto dto = new CargoExcessDto();
        dto.setExcessNo(source.getExcessNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setVesselName(source.getVesselName());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        return dto;
    }

    public CargoExcess toEntity(CargoExcessDto dto) {
        CargoExcess entity = new CargoExcess();
        entity.setExcessNo(dto.getExcessNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setVesselName(dto.getVesselName());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        return entity;
    }

    /**
     * Cargo excess allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAppetite(BigDecimal deductibleAmount) {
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
     * Cargo excess approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAppetite2(BigDecimal deductibleAmount) {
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
     * Cargo excess approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinCapacity(BigDecimal deductibleAmount) {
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
     * Cargo excess enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAppetite3(BigDecimal deductibleAmount) {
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
     * Cargo excess re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinLimit(BigDecimal deductibleAmount) {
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
     * Cargo excess re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAuthority(BigDecimal deductibleAmount) {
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
     * Cargo excess reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAuthority2(BigDecimal deductibleAmount) {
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
     * Cargo excess enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAuthority3(BigDecimal deductibleAmount) {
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
     * Cargo excess validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinCapacity2(BigDecimal deductibleAmount) {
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
