/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoSurveyorMapper - generated from the policy administration domain model; maintained by hand since 2024-09-27.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo surveyor for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2006-05-15
 */
@Component
public class CargoSurveyorMapper {

    public CargoSurveyorDto toDto(CargoSurveyor source) {
        CargoSurveyorDto dto = new CargoSurveyorDto();
        dto.setSurveyorNo(source.getSurveyorNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setNetAmount(source.getNetAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCountryCode(source.getCountryCode());
        dto.setPerilCode(source.getPerilCode());
        dto.setCargoClass(source.getCargoClass());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setVesselName(source.getVesselName());
        dto.setCreatedTs(source.getCreatedTs());
        return dto;
    }

    public CargoSurveyor toEntity(CargoSurveyorDto dto) {
        CargoSurveyor entity = new CargoSurveyor();
        entity.setSurveyorNo(dto.getSurveyorNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setNetAmount(dto.getNetAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCargoClass(dto.getCargoClass());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setVesselName(dto.getVesselName());
        entity.setCreatedTs(dto.getCreatedTs());
        return entity;
    }

    /**
     * Cargo surveyor posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSurveyorWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo surveyor extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSurveyorWithinLimit(BigDecimal netAmount) {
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
     * Cargo surveyor screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSurveyorWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo surveyor reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSurveyorWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo surveyor extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSurveyorWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
