/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectExcessValidator - generated from the policy administration domain model; maintained by hand since 2025-11-19.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves project excess so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2024-10-05
 */
@Component
public class ProjectExcessValidator {

    public List<String> validate(ProjectExcessDto dto) {
        List<String> errors = new ArrayList<>();
        checkExcessNo(dto, errors);
        checkProjectRef(dto, errors);
        checkRatePct(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkReserveAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkContactEmail(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkInsuredName(dto, errors);
        checkSettlementDate(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkExcessNo(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkRatePct(ProjectExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkApprovedFlag(ProjectExcessDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount(ProjectExcessDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount(ProjectExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSumInsured(ProjectExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(ProjectExcessDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEffectiveDate(ProjectExcessDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkInsuredName(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate(ProjectExcessDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkLienFlag(ProjectExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail2(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkExcessNo2(ProjectExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

}
