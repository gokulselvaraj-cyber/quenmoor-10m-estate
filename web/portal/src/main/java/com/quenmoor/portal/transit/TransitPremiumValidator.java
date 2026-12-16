/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPremiumValidator - generated from the policy administration domain model; maintained by hand since 2014-02-10.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles transit premium for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1998-05-14
 */
@Component
public class TransitPremiumValidator {

    public List<String> validate(TransitPremiumDto dto) {
        List<String> errors = new ArrayList<>();
        checkPremiumNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCountryCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkSumInsured(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkBrokerRef(dto, errors);
        checkStatusCode(dto, errors);
        checkLineCount(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkPremiumNo(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedBy(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSumInsured(TransitPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSurveyorRef(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(TransitPremiumDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkBrokerRef(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkStatusCode(TransitPremiumDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLineCount(TransitPremiumDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPriority(TransitPremiumDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
