/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoSettlementValidator - generated from the policy administration domain model; maintained by hand since 2000-08-14.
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
 * Component that validates cargo settlement for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1995-09-04
 */
@Component
public class CargoSettlementValidator {

    public List<String> validate(CargoSettlementDto dto) {
        List<String> errors = new ArrayList<>();
        checkSettlementNo(dto, errors);
        checkCargoRef(dto, errors);
        checkSumInsured(dto, errors);
        checkVoyageRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkTreatyRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkSettlementNo(CargoSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoSettlementDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured(CargoSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVoyageRef(CargoSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount(CargoSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkUpdatedTs(CargoSettlementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCancelledFlag(CargoSettlementDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSettlementDate(CargoSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTreatyRef(CargoSettlementDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(CargoSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkTaxAmount2(CargoSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
