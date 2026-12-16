/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInspectionValidator - generated from the policy administration domain model; maintained by hand since 2019-02-11.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates project inspection when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2003-09-23
 */
@Component
public class ProjectInspectionValidator {

    public List<String> validate(ProjectInspectionDto dto) {
        List<String> errors = new ArrayList<>();
        checkInspectionNo(dto, errors);
        checkProjectRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkStatusCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkExpiryDate(dto, errors);
        checkLienFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSumInsured(dto, errors);
        checkCountryCode(dto, errors);
        checkBrokerRef(dto, errors);
        checkPriority(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkInspectionNo(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkStatusCode(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag(ProjectInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkExpiryDate(ProjectInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLienFlag(ProjectInspectionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag(ProjectInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSumInsured(ProjectInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCountryCode(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPriority(ProjectInspectionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkEffectiveDate(ProjectInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkStatusCode2(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPriority2(ProjectInspectionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLienFlag2(ProjectInspectionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(ProjectInspectionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkProjectRef2(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(ProjectInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancelledFlag2(ProjectInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkStatusCode3(ProjectInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
