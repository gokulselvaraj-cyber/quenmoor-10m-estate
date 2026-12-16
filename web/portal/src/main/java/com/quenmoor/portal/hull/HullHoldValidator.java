/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullHoldValidator - generated from the policy administration domain model; maintained by hand since 2015-05-12.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull hold ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1999-11-28
 */
@Component
public class HullHoldValidator {

    public List<String> validate(HullHoldDto dto) {
        List<String> errors = new ArrayList<>();
        checkHoldNo(dto, errors);
        checkHullRef(dto, errors);
        checkContactEmail(dto, errors);
        checkSettlementDate(dto, errors);
        checkRemarks(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPriority(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedBy(dto, errors);
        checkEffectiveDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkStatusCode(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkHoldNo(HullHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullHoldDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkContactEmail(HullHoldDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSettlementDate(HullHoldDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRemarks(HullHoldDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef(HullHoldDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPriority(HullHoldDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount(HullHoldDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedBy(HullHoldDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(HullHoldDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkApprovedFlag(HullHoldDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkStatusCode(HullHoldDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPerilCode(HullHoldDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

}
