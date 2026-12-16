/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAllocationValidator - generated from the policy administration domain model; maintained by hand since 2004-08-11.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates project allocation ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2023-11-09
 */
@Component
public class ProjectAllocationValidator {

    public List<String> validate(ProjectAllocationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAllocationNo(dto, errors);
        checkProjectRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkLienFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkInsuredName(dto, errors);
        checkContactEmail(dto, errors);
        checkLineCount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkAllocationNo(ProjectAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectAllocationDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs(ProjectAllocationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLienFlag(ProjectAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount(ProjectAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBrokerRef(ProjectAllocationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkExpiryDate(ProjectAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkInsuredName(ProjectAllocationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContactEmail(ProjectAllocationDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLineCount(ProjectAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCancelledFlag(ProjectAllocationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge(ProjectAllocationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkReserveAmount(ProjectAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

}
