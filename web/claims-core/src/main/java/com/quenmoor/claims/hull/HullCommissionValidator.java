/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCommissionValidator - generated from the policy administration domain model; maintained by hand since 2016-01-11.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull commission after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1997-05-27
 */
@Component
public class HullCommissionValidator {

    public List<String> validate(HullCommissionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCommissionNo(dto, errors);
        checkHullRef(dto, errors);
        checkLienFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkLineCount(dto, errors);
        checkSumInsured(dto, errors);
        checkStatusCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkCargoClass(dto, errors);
        checkReserveAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkCommissionNo(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullCommissionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag(HullCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount(HullCommissionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLineCount(HullCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSumInsured(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode(HullCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossAmount(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(HullCommissionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate(HullCommissionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkReserveAmount(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkUpdatedTs(HullCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured2(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkUpdatedTs2(HullCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkHullRef2(HullCommissionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag2(HullCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(HullCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount2(HullCommissionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLienFlag4(HullCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCommissionNo2(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkCargoClass2(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkReserveAmount2(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCommissionNo3(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkCommissionNo4(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkLienFlag5(HullCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount3(HullCommissionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount3(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount4(HullCommissionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount4(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSettlementDate2(HullCommissionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkReserveAmount5(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkGrossAmount2(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossAmount3(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkStatusCode2(HullCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkHullRef3(HullCommissionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured3(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSettlementDate3(HullCommissionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate4(HullCommissionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkReserveAmount6(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkStatusCode3(HullCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContainerCount5(HullCommissionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCommissionNo5(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkSumInsured4(HullCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCommissionNo6(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkLienFlag6(HullCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCommissionNo7(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCommissionNo8(HullCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

}
