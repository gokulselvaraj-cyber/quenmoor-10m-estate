/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitClauseValidator - generated from the policy administration domain model; maintained by hand since 2007-04-14.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches transit clause after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2012-05-13
 */
@Component
public class TransitClauseValidator {

    public List<String> validate(TransitClauseDto dto) {
        List<String> errors = new ArrayList<>();
        checkClauseNo(dto, errors);
        checkTransitRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCountryCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPriority(dto, errors);
        checkExpiryDate(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkClauseNo(TransitClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitClauseDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(TransitClauseDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode(TransitClauseDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTaxAmount(TransitClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkApprovedFlag(TransitClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority(TransitClauseDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkExpiryDate(TransitClauseDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPortOfLoading(TransitClauseDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
