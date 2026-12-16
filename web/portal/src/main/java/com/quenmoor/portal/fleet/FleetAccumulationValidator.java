/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAccumulationValidator - generated from the policy administration domain model; maintained by hand since 2021-02-26.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates fleet accumulation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-05-01
 */
@Component
public class FleetAccumulationValidator {

    public List<String> validate(FleetAccumulationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAccumulationNo(dto, errors);
        checkFleetRef(dto, errors);
        checkLineCount(dto, errors);
        checkVoyageRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkQuantity(dto, errors);
        checkPerilCode(dto, errors);
        checkCountryCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkAccumulationNo(FleetAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetAccumulationDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkLineCount(FleetAccumulationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVoyageRef(FleetAccumulationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(FleetAccumulationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity(FleetAccumulationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPerilCode(FleetAccumulationDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCountryCode(FleetAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCancelledFlag(FleetAccumulationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkDeductibleAmount(FleetAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSurveyorRef(FleetAccumulationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(FleetAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkUpdatedTs(FleetAccumulationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

}
