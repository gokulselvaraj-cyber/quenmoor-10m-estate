/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandAdjusterValidator - generated from the policy administration domain model; maintained by hand since 2016-03-27.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates inland adjuster after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1997-12-22
 */
@Component
public class InlandAdjusterValidator {

    public List<String> validate(InlandAdjusterDto dto) {
        List<String> errors = new ArrayList<>();
        checkAdjusterNo(dto, errors);
        checkInlandRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkInsuredName(dto, errors);
        checkCreatedTs(dto, errors);
        checkLineCount(dto, errors);
        checkPriority(dto, errors);
        checkRemarks(dto, errors);
        checkExpiryDate(dto, errors);
        checkQuantity(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkAdjusterNo(InlandAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandAdjusterDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(InlandAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTreatyRef(InlandAdjusterDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(InlandAdjusterDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedTs(InlandAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount(InlandAdjusterDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPriority(InlandAdjusterDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRemarks(InlandAdjusterDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkExpiryDate(InlandAdjusterDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuantity(InlandAdjusterDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCargoClass(InlandAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCreatedTs2(InlandAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity2(InlandAdjusterDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTaxAmount2(InlandAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority2(InlandAdjusterDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
