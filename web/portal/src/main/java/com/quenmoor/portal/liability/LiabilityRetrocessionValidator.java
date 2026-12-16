/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRetrocessionValidator - generated from the policy administration domain model; maintained by hand since 2023-04-02.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates liability retrocession when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1997-09-28
 */
@Component
public class LiabilityRetrocessionValidator {

    public List<String> validate(LiabilityRetrocessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkRetrocessionNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkContainerCount(dto, errors);
        checkSumInsured(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkQuantity(dto, errors);
        checkCurrencyCode(dto, errors);
        checkNetAmount(dto, errors);
        checkSettlementDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedBy(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkRetrocessionNo(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkContainerCount(LiabilityRetrocessionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSumInsured(LiabilityRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkInsuredName(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount(LiabilityRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCargoClass(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkQuantity(LiabilityRetrocessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCurrencyCode(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkNetAmount(LiabilityRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSettlementDate(LiabilityRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkUpdatedTs(LiabilityRetrocessionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedBy(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLienFlag(LiabilityRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount2(LiabilityRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkInsuredName2(LiabilityRetrocessionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
