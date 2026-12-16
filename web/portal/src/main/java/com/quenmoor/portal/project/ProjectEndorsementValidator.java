/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectEndorsementValidator - generated from the policy administration domain model; maintained by hand since 2025-07-13.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on project endorsement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2023-07-26
 */
@Component
public class ProjectEndorsementValidator {

    public List<String> validate(ProjectEndorsementDto dto) {
        List<String> errors = new ArrayList<>();
        checkEndorsementNo(dto, errors);
        checkProjectRef(dto, errors);
        checkStatusCode(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkRemarks(dto, errors);
        checkCancelledFlag(dto, errors);
        checkQuantity(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkEndorsementNo(ProjectEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectEndorsementDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode(ProjectEndorsementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs(ProjectEndorsementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount(ProjectEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag(ProjectEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkRemarks(ProjectEndorsementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCancelledFlag(ProjectEndorsementDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkQuantity(ProjectEndorsementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCargoClass(ProjectEndorsementDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkQuantity2(ProjectEndorsementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag2(ProjectEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
