/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRouteValidator - generated from the policy administration domain model; maintained by hand since 2006-12-16.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches marine route so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1999-04-21
 */
@Component
public class MarineRouteValidator {

    public List<String> validate(MarineRouteDto dto) {
        List<String> errors = new ArrayList<>();
        checkRouteNo(dto, errors);
        checkMarineRef(dto, errors);
        checkSumInsured(dto, errors);
        checkVoyageRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkNetAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkCreatedBy(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkRouteNo(MarineRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineRouteDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured(MarineRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVoyageRef(MarineRouteDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate(MarineRouteDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkDeductibleAmount(MarineRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkEffectiveDate(MarineRouteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount(MarineRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCancelledFlag(MarineRouteDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossAmount(MarineRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedBy(MarineRouteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPerilCode(MarineRouteDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVoyageRef2(MarineRouteDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkMarineRef2(MarineRouteDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkEffectiveDate2(MarineRouteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount2(MarineRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPerilCode2(MarineRouteDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkMarineRef3(MarineRouteDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

}
