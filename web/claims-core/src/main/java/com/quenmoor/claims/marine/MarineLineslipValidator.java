/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLineslipValidator - generated from the policy administration domain model; maintained by hand since 1996-03-19.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts marine lineslip for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2006-12-01
 */
@Component
public class MarineLineslipValidator {

    public List<String> validate(MarineLineslipDto dto) {
        List<String> errors = new ArrayList<>();
        checkLineslipNo(dto, errors);
        checkMarineRef(dto, errors);
        checkLineCount(dto, errors);
        checkRemarks(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSumInsured(dto, errors);
        checkContainerCount(dto, errors);
        checkPriority(dto, errors);
        checkReserveAmount(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkLineslipNo(MarineLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineLineslipDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkLineCount(MarineLineslipDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRemarks(MarineLineslipDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef(MarineLineslipDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured(MarineLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContainerCount(MarineLineslipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPriority(MarineLineslipDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReserveAmount(MarineLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSettlementDate(MarineLineslipDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
