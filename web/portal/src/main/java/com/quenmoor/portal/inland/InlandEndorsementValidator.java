/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandEndorsementValidator - generated from the policy administration domain model; maintained by hand since 1997-06-21.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles inland endorsement after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1996-04-15
 */
@Component
public class InlandEndorsementValidator {

    public List<String> validate(InlandEndorsementDto dto) {
        List<String> errors = new ArrayList<>();
        checkEndorsementNo(dto, errors);
        checkInlandRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkNetAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkExpiryDate(dto, errors);
        checkContainerCount(dto, errors);
        checkRatePct(dto, errors);
        checkVesselName(dto, errors);
        checkPriority(dto, errors);
        checkReserveAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkEndorsementNo(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(InlandEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkNetAmount(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkLienFlag(InlandEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExpiryDate(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkContainerCount(InlandEndorsementDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkRatePct(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVesselName(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPriority(InlandEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReserveAmount(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkEffectiveDate(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate2(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPriority2(InlandEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkNetAmount2(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkLienFlag2(InlandEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEndorsementNo2(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkContainerCount2(InlandEndorsementDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkEndorsementNo3(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPriority3(InlandEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReserveAmount2(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount3(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkEffectiveDate4(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVesselName2(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkNetAmount3(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRatePct2(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedTs2(InlandEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount4(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkEffectiveDate5(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct3(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedTs3(InlandEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs4(InlandEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEffectiveDate6(InlandEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount4(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEndorsementNo4(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount5(InlandEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority4(InlandEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLienFlag3(InlandEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEndorsementNo5(InlandEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs5(InlandEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

}
