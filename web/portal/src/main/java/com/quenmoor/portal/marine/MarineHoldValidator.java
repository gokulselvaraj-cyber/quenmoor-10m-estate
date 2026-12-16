/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineHoldValidator - generated from the policy administration domain model; maintained by hand since 2012-01-20.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles marine hold when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2023-03-15
 */
@Component
public class MarineHoldValidator {

    public List<String> validate(MarineHoldDto dto) {
        List<String> errors = new ArrayList<>();
        checkHoldNo(dto, errors);
        checkMarineRef(dto, errors);
        checkPerilCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkRatePct(dto, errors);
        checkSettlementDate(dto, errors);
        checkNetAmount(dto, errors);
        checkCreatedBy(dto, errors);
        checkExpiryDate(dto, errors);
        checkEffectiveDate(dto, errors);
        checkTreatyRef(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkHoldNo(MarineHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineHoldDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(MarineHoldDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSurveyorRef(MarineHoldDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(MarineHoldDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge(MarineHoldDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkRatePct(MarineHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSettlementDate(MarineHoldDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkNetAmount(MarineHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCreatedBy(MarineHoldDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(MarineHoldDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate(MarineHoldDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkTreatyRef(MarineHoldDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured(MarineHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

}
