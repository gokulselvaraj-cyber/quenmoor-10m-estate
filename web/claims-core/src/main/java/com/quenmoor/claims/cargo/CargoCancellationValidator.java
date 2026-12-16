/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCancellationValidator - generated from the policy administration domain model; maintained by hand since 1996-09-05.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives cargo cancellation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2016-04-09
 */
@Component
public class CargoCancellationValidator {

    public List<String> validate(CargoCancellationDto dto) {
        List<String> errors = new ArrayList<>();
        checkCancellationNo(dto, errors);
        checkCargoRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkPriority(dto, errors);
        checkExpiryDate(dto, errors);
        checkRatePct(dto, errors);
        checkQuantity(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkCancellationNo(CargoCancellationDto dto, List<String> errors) {
        String value = dto.getCancellationNo();
        if (value == null || value.isBlank()) {
            errors.add("Cancellation no is required");
        } else if (value.length() > 12) {
            errors.add("Cancellation no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoCancellationDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(CargoCancellationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount(CargoCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCountryCode(CargoCancellationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPriority(CargoCancellationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkExpiryDate(CargoCancellationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkRatePct(CargoCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity(CargoCancellationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkApprovedFlag(CargoCancellationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority2(CargoCancellationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
