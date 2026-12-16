/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoBordereauValidator - generated from the policy administration domain model; maintained by hand since 2017-03-03.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo bordereau after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1996-02-11
 */
@Component
public class CargoBordereauValidator {

    public List<String> validate(CargoBordereauDto dto) {
        List<String> errors = new ArrayList<>();
        checkBordereauNo(dto, errors);
        checkCargoRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkCancelledFlag(dto, errors);
        checkUpdatedTs(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkBordereauNo(CargoBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoBordereauDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount(CargoBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkStatusCode(CargoBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(CargoBordereauDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(CargoBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkUpdatedTs(CargoBordereauDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfDischarge(CargoBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkInsuredName(CargoBordereauDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossWeightKg(CargoBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
