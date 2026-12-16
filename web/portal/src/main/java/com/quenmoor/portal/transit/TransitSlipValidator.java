/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSlipValidator - generated from the policy administration domain model; maintained by hand since 2020-05-04.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates transit slip for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1996-04-17
 */
@Component
public class TransitSlipValidator {

    public List<String> validate(TransitSlipDto dto) {
        List<String> errors = new ArrayList<>();
        checkSlipNo(dto, errors);
        checkTransitRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkSettlementDate(dto, errors);
        checkExpiryDate(dto, errors);
        checkSumInsured(dto, errors);
        checkRemarks(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCargoClass(dto, errors);
        checkVoyageRef(dto, errors);
        return errors;
    }

    private void checkSlipNo(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitSlipDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSettlementDate(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkExpiryDate(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSumInsured(TransitSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks(TransitSlipDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkVoyageRef(TransitSlipDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate2(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSlipNo2(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkCargoClass2(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass3(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkVoyageRef2(TransitSlipDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass4(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkEffectiveDate2(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkTransitRef2(TransitSlipDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef3(TransitSlipDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef2(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRemarks2(TransitSlipDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCargoClass5(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass6(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSlipNo3(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkSlipNo4(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkEffectiveDate4(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCargoClass7(TransitSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSumInsured2(TransitSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkEffectiveDate5(TransitSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorRef3(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkRemarks3(TransitSlipDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef4(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSlipNo5(TransitSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkSumInsured3(TransitSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

}
