/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineReconciliationValidator - generated from the policy administration domain model; maintained by hand since 2011-07-22.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates marine reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2005-06-17
 */
@Component
public class MarineReconciliationValidator {

    public List<String> validate(MarineReconciliationDto dto) {
        List<String> errors = new ArrayList<>();
        checkReconciliationNo(dto, errors);
        checkMarineRef(dto, errors);
        checkLineCount(dto, errors);
        checkVoyageRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkExpiryDate(dto, errors);
        checkCreatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkReconciliationNo(MarineReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineReconciliationDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(MarineReconciliationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVoyageRef(MarineReconciliationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkEffectiveDate(MarineReconciliationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkExpiryDate(MarineReconciliationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCreatedTs(MarineReconciliationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount(MarineReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCancelledFlag(MarineReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVesselName(MarineReconciliationDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(MarineReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

}
