/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectLimitValidator - generated from the policy administration domain model; maintained by hand since 2017-09-16.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses project limit for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2005-12-17
 */
@Component
public class ProjectLimitValidator {

    public List<String> validate(ProjectLimitDto dto) {
        List<String> errors = new ArrayList<>();
        checkLimitNo(dto, errors);
        checkProjectRef(dto, errors);
        checkLineCount(dto, errors);
        checkPriority(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkNetAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkLimitNo(ProjectLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectLimitDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(ProjectLimitDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPriority(ProjectLimitDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCancelledFlag(ProjectLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSurveyorRef(ProjectLimitDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(ProjectLimitDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkNetAmount(ProjectLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPortOfDischarge(ProjectLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkReserveAmount(ProjectLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

}
