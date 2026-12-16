/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitConditionValidator - generated from the policy administration domain model; maintained by hand since 2024-11-26.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses transit condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2017-05-03
 */
@Component
public class TransitConditionValidator {

    public List<String> validate(TransitConditionDto dto) {
        List<String> errors = new ArrayList<>();
        checkConditionNo(dto, errors);
        checkTransitRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkPriority(dto, errors);
        checkStatusCode(dto, errors);
        checkCountryCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkGrossAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedTs(dto, errors);
        checkCreatedBy(dto, errors);
        return errors;
    }

    private void checkConditionNo(TransitConditionDto dto, List<String> errors) {
        String value = dto.getConditionNo();
        if (value == null || value.isBlank()) {
            errors.add("Condition no is required");
        } else if (value.length() > 12) {
            errors.add("Condition no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitConditionDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate(TransitConditionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPriority(TransitConditionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatusCode(TransitConditionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCountryCode(TransitConditionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTaxAmount(TransitConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossAmount(TransitConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkUpdatedTs(TransitConditionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs(TransitConditionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedBy(TransitConditionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
