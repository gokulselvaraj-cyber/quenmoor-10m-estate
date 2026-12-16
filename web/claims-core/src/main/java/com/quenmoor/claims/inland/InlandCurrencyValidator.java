/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCurrencyValidator - generated from the policy administration domain model; maintained by hand since 1994-09-04.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags inland currency for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2006-08-15
 */
@Component
public class InlandCurrencyValidator {

    public List<String> validate(InlandCurrencyDto dto) {
        List<String> errors = new ArrayList<>();
        checkCurrencyNo(dto, errors);
        checkInlandRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkRatePct(dto, errors);
        checkContactEmail(dto, errors);
        checkTaxAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkSurveyorRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkCurrencyNo(InlandCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandCurrencyDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(InlandCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCurrencyCode(InlandCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRatePct(InlandCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkContactEmail(InlandCurrencyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTaxAmount(InlandCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs(InlandCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSurveyorRef(InlandCurrencyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(InlandCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
