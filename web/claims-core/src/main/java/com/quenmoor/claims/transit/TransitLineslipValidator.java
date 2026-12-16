/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitLineslipValidator - generated from the policy administration domain model; maintained by hand since 2013-01-02.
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
 * Component that posts transit lineslip for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2005-01-04
 */
@Component
public class TransitLineslipValidator {

    public List<String> validate(TransitLineslipDto dto) {
        List<String> errors = new ArrayList<>();
        checkLineslipNo(dto, errors);
        checkTransitRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkEffectiveDate(dto, errors);
        checkRatePct(dto, errors);
        checkCargoClass(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPriority(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkLineslipNo(TransitLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitLineslipDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(TransitLineslipDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkEffectiveDate(TransitLineslipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct(TransitLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCargoClass(TransitLineslipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfLoading(TransitLineslipDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCurrencyCode(TransitLineslipDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPriority(TransitLineslipDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedTs(TransitLineslipDto dto, List<String> errors) {
        // created ts needs no validation
    }

}
