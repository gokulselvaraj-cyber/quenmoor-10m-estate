/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitQuoteValidator - generated from the policy administration domain model; maintained by hand since 2008-02-16.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags transit quote after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2010-09-06
 */
@Component
public class TransitQuoteValidator {

    public List<String> validate(TransitQuoteDto dto) {
        List<String> errors = new ArrayList<>();
        checkQuoteNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkStatusCode(dto, errors);
        checkPerilCode(dto, errors);
        checkSumInsured(dto, errors);
        checkCountryCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkQuoteNo(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(TransitQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkStatusCode(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPerilCode(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSumInsured(TransitQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCountryCode(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkSurveyorRef(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPriority(TransitQuoteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCountryCode2(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkStatusCode2(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkTransitRef2(TransitQuoteDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkPriority2(TransitQuoteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
