/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInsuredValidator - generated from the policy administration domain model; maintained by hand since 2019-10-10.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates transit insured ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1999-09-27
 */
@Component
public class TransitInsuredValidator {

    public List<String> validate(TransitInsuredDto dto) {
        List<String> errors = new ArrayList<>();
        checkInsuredNo(dto, errors);
        checkTransitRef(dto, errors);
        checkRemarks(dto, errors);
        checkEffectiveDate(dto, errors);
        checkSettlementDate(dto, errors);
        checkCreatedBy(dto, errors);
        checkSurveyorRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkInsuredNo(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getInsuredNo();
        if (value == null || value.isBlank()) {
            errors.add("Insured no is required");
        } else if (value.length() > 12) {
            errors.add("Insured no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkRemarks(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkEffectiveDate(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSettlementDate(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCreatedBy(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(TransitInsuredDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCountryCode(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLienFlag(TransitInsuredDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTransitRef2(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef2(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkRemarks2(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTransitRef3(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkInsuredNo2(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getInsuredNo();
        if (value == null || value.isBlank()) {
            errors.add("Insured no is required");
        } else if (value.length() > 12) {
            errors.add("Insured no must not exceed 12 characters");
        }
    }

    private void checkInsuredNo3(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getInsuredNo();
        if (value == null || value.isBlank()) {
            errors.add("Insured no is required");
        } else if (value.length() > 12) {
            errors.add("Insured no must not exceed 12 characters");
        }
    }

    private void checkRemarks3(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkApprovedFlag2(TransitInsuredDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkEffectiveDate2(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorRef3(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef4(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate3(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRemarks4(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkApprovedFlag3(TransitInsuredDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRemarks5(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSettlementDate4(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkApprovedFlag4(TransitInsuredDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate5(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate6(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCreatedBy2(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSettlementDate7(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRemarks6(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRemarks7(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSettlementDate8(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSurveyorRef5(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef6(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLienFlag2(TransitInsuredDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTransitRef4(TransitInsuredDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate9(TransitInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkApprovedFlag5(TransitInsuredDto dto, List<String> errors) {
        // approved flag needs no validation
    }

}
