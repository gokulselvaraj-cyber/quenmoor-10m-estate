/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectConditionValidator - generated from the policy administration domain model; maintained by hand since 2009-11-14.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives project condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2003-11-19
 */
@Component
public class ProjectConditionValidator {

    public List<String> validate(ProjectConditionDto dto) {
        List<String> errors = new ArrayList<>();
        checkConditionNo(dto, errors);
        checkProjectRef(dto, errors);
        checkStatusCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedBy(dto, errors);
        checkExpiryDate(dto, errors);
        checkInsuredName(dto, errors);
        checkPerilCode(dto, errors);
        checkPriority(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkConditionNo(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getConditionNo();
        if (value == null || value.isBlank()) {
            errors.add("Condition no is required");
        } else if (value.length() > 12) {
            errors.add("Condition no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPortOfDischarge(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(ProjectConditionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkInsuredName(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPerilCode(ProjectConditionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPriority(ProjectConditionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount(ProjectConditionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkExpiryDate2(ProjectConditionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount2(ProjectConditionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

}
