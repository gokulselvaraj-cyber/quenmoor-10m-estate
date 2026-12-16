/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSettlementValidator - generated from the policy administration domain model; maintained by hand since 2007-08-03.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates project settlement for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2023-01-25
 */
@Component
public class ProjectSettlementValidator {

    public List<String> validate(ProjectSettlementDto dto) {
        List<String> errors = new ArrayList<>();
        checkSettlementNo(dto, errors);
        checkProjectRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkVoyageRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkGrossAmount(dto, errors);
        return errors;
    }

    private void checkSettlementNo(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured(ProjectSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedTs(ProjectSettlementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount(ProjectSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCurrencyCode(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg(ProjectSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossAmount(ProjectSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSettlementNo2(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkVoyageRef2(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs2(ProjectSettlementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCurrencyCode2(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkVoyageRef3(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVoyageRef4(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementNo3(ProjectSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

}
