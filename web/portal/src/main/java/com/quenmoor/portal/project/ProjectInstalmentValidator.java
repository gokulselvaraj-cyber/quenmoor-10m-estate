/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInstalmentValidator - generated from the policy administration domain model; maintained by hand since 2011-06-23.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates project instalment for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2015-07-18
 */
@Component
public class ProjectInstalmentValidator {

    public List<String> validate(ProjectInstalmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkInstalmentNo(dto, errors);
        checkProjectRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkTreatyRef(dto, errors);
        checkCountryCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedBy(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkInstalmentNo(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate(ProjectInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTreatyRef(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkSurveyorRef(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(ProjectInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkProjectRef2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkProjectRef3(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate2(ProjectInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTreatyRef3(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef4(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkProjectRef4(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkInstalmentNo2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTreatyRef5(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate3(ProjectInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkProjectRef5(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(ProjectInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCreatedBy2(ProjectInstalmentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
