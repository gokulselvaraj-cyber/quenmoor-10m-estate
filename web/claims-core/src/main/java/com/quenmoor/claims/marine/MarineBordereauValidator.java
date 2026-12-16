/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineBordereauValidator - generated from the policy administration domain model; maintained by hand since 2015-11-12.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags marine bordereau for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2004-08-07
 */
@Component
public class MarineBordereauValidator {

    public List<String> validate(MarineBordereauDto dto) {
        List<String> errors = new ArrayList<>();
        checkBordereauNo(dto, errors);
        checkMarineRef(dto, errors);
        checkPriority(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkVoyageRef(dto, errors);
        checkCargoClass(dto, errors);
        checkUpdatedTs(dto, errors);
        checkLineCount(dto, errors);
        checkStatusCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkRatePct(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCreatedBy(dto, errors);
        return errors;
    }

    private void checkBordereauNo(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkPriority(MarineBordereauDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfDischarge(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVoyageRef(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs(MarineBordereauDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount(MarineBordereauDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkStatusCode(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg(MarineBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct(MarineBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkEffectiveDate(MarineBordereauDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCreatedBy(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge3(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate2(MarineBordereauDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossWeightKg2(MarineBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPortOfDischarge4(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPriority2(MarineBordereauDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatusCode2(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkEffectiveDate3(MarineBordereauDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs2(MarineBordereauDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs3(MarineBordereauDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount2(MarineBordereauDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPortOfDischarge5(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge6(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCargoClass2(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge7(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkBordereauNo2(MarineBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkRatePct2(MarineBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
