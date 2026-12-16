/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreExcessValidator - generated from the policy administration domain model; maintained by hand since 2014-11-19.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags offshore excess for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2018-12-09
 */
@Component
public class OffshoreExcessValidator {

    public List<String> validate(OffshoreExcessDto dto) {
        List<String> errors = new ArrayList<>();
        checkExcessNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkContainerCount(dto, errors);
        checkSettlementDate(dto, errors);
        checkSumInsured(dto, errors);
        checkVesselName(dto, errors);
        checkEffectiveDate(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkExcessNo(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCurrencyCode(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContainerCount(OffshoreExcessDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSettlementDate(OffshoreExcessDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured(OffshoreExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVesselName(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkEffectiveDate(OffshoreExcessDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLineCount(OffshoreExcessDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCurrencyCode2(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkExcessNo2(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(OffshoreExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkOffshoreRef2(OffshoreExcessDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkLineCount2(OffshoreExcessDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkEffectiveDate2(OffshoreExcessDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate3(OffshoreExcessDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

}
