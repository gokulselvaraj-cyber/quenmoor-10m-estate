/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandAccumulationValidator - generated from the policy administration domain model; maintained by hand since 2012-09-24.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses inland accumulation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2024-03-28
 */
@Component
public class InlandAccumulationValidator {

    public List<String> validate(InlandAccumulationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAccumulationNo(dto, errors);
        checkInlandRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkExpiryDate(dto, errors);
        checkLineCount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkLienFlag(dto, errors);
        checkNetAmount(dto, errors);
        checkVesselName(dto, errors);
        checkCargoClass(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkAccumulationNo(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount(InlandAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkExpiryDate(InlandAccumulationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount(InlandAccumulationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkApprovedFlag(InlandAccumulationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSurveyorRef(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(InlandAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLienFlag(InlandAccumulationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount(InlandAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkVesselName(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCargoClass(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfLoading(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLienFlag2(InlandAccumulationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExpiryDate2(InlandAccumulationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount2(InlandAccumulationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVesselName2(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLienFlag3(InlandAccumulationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSurveyorRef2(InlandAccumulationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkNetAmount2(InlandAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

}
