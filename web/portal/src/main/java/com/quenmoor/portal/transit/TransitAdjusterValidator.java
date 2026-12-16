/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAdjusterValidator - generated from the policy administration domain model; maintained by hand since 2006-09-13.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates transit adjuster once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2007-10-16
 */
@Component
public class TransitAdjusterValidator {

    public List<String> validate(TransitAdjusterDto dto) {
        List<String> errors = new ArrayList<>();
        checkAdjusterNo(dto, errors);
        checkTransitRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCargoClass(dto, errors);
        checkUpdatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkAdjusterNo(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount(TransitAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorRef(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs(TransitAdjusterDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkDeductibleAmount(TransitAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag(TransitAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount(TransitAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkExpiryDate(TransitAdjusterDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkUpdatedTs2(TransitAdjusterDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkDeductibleAmount2(TransitAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag2(TransitAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkUpdatedTs3(TransitAdjusterDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount2(TransitAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag3(TransitAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag4(TransitAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount2(TransitAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkExpiryDate2(TransitAdjusterDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass2(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSurveyorRef2(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs4(TransitAdjusterDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSurveyorRef3(TransitAdjusterDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

}
