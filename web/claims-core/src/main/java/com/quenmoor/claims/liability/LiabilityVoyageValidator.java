/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityVoyageValidator - generated from the policy administration domain model; maintained by hand since 2007-09-21.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles liability voyage so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2023-05-27
 */
@Component
public class LiabilityVoyageValidator {

    public List<String> validate(LiabilityVoyageDto dto) {
        List<String> errors = new ArrayList<>();
        checkVoyageNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkContainerCount(dto, errors);
        checkLineCount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkBrokerRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkVoyageNo(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkCreatedBy(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkContainerCount(LiabilityVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLineCount(LiabilityVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkDeductibleAmount(LiabilityVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCurrencyCode(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSettlementDate(LiabilityVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkUpdatedTs(LiabilityVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLiabilityRef2(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkContainerCount2(LiabilityVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLiabilityRef3(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkCurrencyCode2(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLineCount2(LiabilityVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVoyageNo2(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode3(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef2(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkUpdatedTs2(LiabilityVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs3(LiabilityVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageNo3(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(LiabilityVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContainerCount3(LiabilityVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs4(LiabilityVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs5(LiabilityVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCurrencyCode4(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkDeductibleAmount2(LiabilityVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageNo4(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef4(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkVoyageNo5(LiabilityVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs6(LiabilityVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSettlementDate3(LiabilityVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
