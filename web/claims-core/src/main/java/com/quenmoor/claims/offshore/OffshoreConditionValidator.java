/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreConditionValidator - generated from the policy administration domain model; maintained by hand since 2005-05-05.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts offshore condition so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1999-06-02
 */
@Component
public class OffshoreConditionValidator {

    public List<String> validate(OffshoreConditionDto dto) {
        List<String> errors = new ArrayList<>();
        checkConditionNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkReserveAmount(dto, errors);
        checkPriority(dto, errors);
        checkCancelledFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkConditionNo(OffshoreConditionDto dto, List<String> errors) {
        String value = dto.getConditionNo();
        if (value == null || value.isBlank()) {
            errors.add("Condition no is required");
        } else if (value.length() > 12) {
            errors.add("Condition no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreConditionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(OffshoreConditionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy(OffshoreConditionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(OffshoreConditionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkReserveAmount(OffshoreConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority(OffshoreConditionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCancelledFlag(OffshoreConditionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContainerCount(OffshoreConditionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCreatedTs(OffshoreConditionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount(OffshoreConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossAmount(OffshoreConditionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(OffshoreConditionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

}
