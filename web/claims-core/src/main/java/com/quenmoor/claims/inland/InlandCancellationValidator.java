/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCancellationValidator - generated from the policy administration domain model; maintained by hand since 2008-12-03.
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
 * Component that reports on inland cancellation ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2011-03-14
 */
@Component
public class InlandCancellationValidator {

    public List<String> validate(InlandCancellationDto dto) {
        List<String> errors = new ArrayList<>();
        checkCancellationNo(dto, errors);
        checkInlandRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkInsuredName(dto, errors);
        checkLineCount(dto, errors);
        checkRatePct(dto, errors);
        checkContactEmail(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkExpiryDate(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkCancellationNo(InlandCancellationDto dto, List<String> errors) {
        String value = dto.getCancellationNo();
        if (value == null || value.isBlank()) {
            errors.add("Cancellation no is required");
        } else if (value.length() > 12) {
            errors.add("Cancellation no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandCancellationDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(InlandCancellationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInsuredName(InlandCancellationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLineCount(InlandCancellationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRatePct(InlandCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkContactEmail(InlandCancellationDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfDischarge(InlandCancellationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(InlandCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkExpiryDate(InlandCancellationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate(InlandCancellationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCurrencyCode(InlandCancellationDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount(InlandCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCancelledFlag(InlandCancellationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

}
