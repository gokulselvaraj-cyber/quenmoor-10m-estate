/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullConditionValidator - generated from the policy administration domain model; maintained by hand since 2015-11-10.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull condition ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2021-02-14
 */
@Component
public class HullConditionValidator {

    public List<String> validate(HullConditionDto dto) {
        List<String> errors = new ArrayList<>();
        checkConditionNo(dto, errors);
        checkHullRef(dto, errors);
        checkLineCount(dto, errors);
        checkStatusCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkLienFlag(dto, errors);
        checkQuantity(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkConditionNo(HullConditionDto dto, List<String> errors) {
        String value = dto.getConditionNo();
        if (value == null || value.isBlank()) {
            errors.add("Condition no is required");
        } else if (value.length() > 12) {
            errors.add("Condition no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullConditionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkLineCount(HullConditionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkStatusCode(HullConditionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossAmount(HullConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTreatyRef(HullConditionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(HullConditionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity(HullConditionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSurveyorRef(HullConditionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(HullConditionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured(HullConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancelledFlag2(HullConditionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

}
