/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCarrierValidator - generated from the policy administration domain model; maintained by hand since 2000-08-17.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates hull carrier when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2017-04-10
 */
@Component
public class HullCarrierValidator {

    public List<String> validate(HullCarrierDto dto) {
        List<String> errors = new ArrayList<>();
        checkCarrierNo(dto, errors);
        checkHullRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkPerilCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkLineCount(dto, errors);
        checkTreatyRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkExpiryDate(dto, errors);
        checkCargoClass(dto, errors);
        checkLienFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkCarrierNo(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullCarrierDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPerilCode(HullCarrierDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkGrossAmount(HullCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLineCount(HullCarrierDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTreatyRef(HullCarrierDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(HullCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName(HullCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkExpiryDate(HullCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag(HullCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate(HullCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPerilCode2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkGrossAmount2(HullCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag2(HullCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount2(HullCarrierDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCargoClass2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCarrierNo2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCancelledFlag2(HullCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCargoClass3(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTreatyRef2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass4(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCancelledFlag3(HullCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName3(HullCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount3(HullCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag3(HullCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkHullRef2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkLineCount3(HullCarrierDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLienFlag4(HullCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoClass5(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass6(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag5(HullCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExpiryDate2(HullCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkHullRef3(HullCarrierDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount4(HullCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossAmount5(HullCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTreatyRef3(HullCarrierDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate2(HullCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkHullRef4(HullCarrierDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkCarrierNo3(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(HullCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCancelledFlag4(HullCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag6(HullCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedBy2(HullCarrierDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkInsuredName4(HullCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount6(HullCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

}
