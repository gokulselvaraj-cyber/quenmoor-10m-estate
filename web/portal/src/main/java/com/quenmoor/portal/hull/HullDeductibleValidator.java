/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullDeductibleValidator - generated from the policy administration domain model; maintained by hand since 2012-05-03.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates hull deductible for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-11-20
 */
@Component
public class HullDeductibleValidator {

    public List<String> validate(HullDeductibleDto dto) {
        List<String> errors = new ArrayList<>();
        checkDeductibleNo(dto, errors);
        checkHullRef(dto, errors);
        checkPerilCode(dto, errors);
        checkInsuredName(dto, errors);
        checkExpiryDate(dto, errors);
        checkLineCount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkVesselName(dto, errors);
        checkCreatedTs(dto, errors);
        checkRemarks(dto, errors);
        checkPriority(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkDeductibleNo(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkPerilCode(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkInsuredName(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkExpiryDate(HullDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount(HullDeductibleDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPortOfDischarge(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVesselName(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs(HullDeductibleDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRemarks(HullDeductibleDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPriority(HullDeductibleDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkQuantity(HullDeductibleDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
