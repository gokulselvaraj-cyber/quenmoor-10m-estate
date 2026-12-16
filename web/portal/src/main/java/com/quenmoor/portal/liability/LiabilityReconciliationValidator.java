/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityReconciliationValidator - generated from the policy administration domain model; maintained by hand since 2005-04-04.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates liability reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2010-07-12
 */
@Component
public class LiabilityReconciliationValidator {

    public List<String> validate(LiabilityReconciliationDto dto) {
        List<String> errors = new ArrayList<>();
        checkReconciliationNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkPriority(dto, errors);
        checkInsuredName(dto, errors);
        checkCreatedBy(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkReconciliationNo(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(LiabilityReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag(LiabilityReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSettlementDate(LiabilityReconciliationDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPriority(LiabilityReconciliationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkInsuredName(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedBy(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkReserveAmount(LiabilityReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkInsuredName2(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkReconciliationNo2(LiabilityReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

}
