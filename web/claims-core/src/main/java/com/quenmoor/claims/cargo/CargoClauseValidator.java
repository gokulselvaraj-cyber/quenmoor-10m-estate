/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoClauseValidator - generated from the policy administration domain model; maintained by hand since 1998-10-28.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates cargo clause for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2012-02-02
 */
@Component
public class CargoClauseValidator {

    public List<String> validate(CargoClauseDto dto) {
        List<String> errors = new ArrayList<>();
        checkClauseNo(dto, errors);
        checkCargoRef(dto, errors);
        checkPerilCode(dto, errors);
        checkVoyageRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkStatusCode(dto, errors);
        checkInsuredName(dto, errors);
        checkLineCount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkClauseNo(CargoClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoClauseDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkPerilCode(CargoClauseDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVoyageRef(CargoClauseDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(CargoClauseDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(CargoClauseDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkInsuredName(CargoClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLineCount(CargoClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkApprovedFlag(CargoClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag(CargoClauseDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCurrencyCode(CargoClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(CargoClauseDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContactEmail(CargoClauseDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag2(CargoClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag3(CargoClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode2(CargoClauseDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSurveyorRef2(CargoClauseDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(CargoClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkInsuredName2(CargoClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
