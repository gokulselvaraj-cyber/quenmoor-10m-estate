/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePolicyValidator - generated from the policy administration domain model; maintained by hand since 1995-08-26.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses reinsurance policy for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2011-03-28
 */
@Component
public class ReinsurancePolicyValidator {

    public List<String> validate(ReinsurancePolicyDto dto) {
        List<String> errors = new ArrayList<>();
        checkPolicyNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkLienFlag(dto, errors);
        checkQuantity(dto, errors);
        checkReserveAmount(dto, errors);
        checkCreatedBy(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkPolicyNo(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate(ReinsurancePolicyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkApprovedFlag(ReinsurancePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSurveyorRef(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLienFlag(ReinsurancePolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity(ReinsurancePolicyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkReserveAmount(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCreatedBy(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(ReinsurancePolicyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkReinsuranceRef2(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef2(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef3(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(ReinsurancePolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossWeightKg2(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPolicyNo2(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorRef2(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPolicyNo3(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg3(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkQuantity2(ReinsurancePolicyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTreatyRef4(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount3(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount4(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount5(ReinsurancePolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPolicyNo4(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkCreatedBy2(ReinsurancePolicyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
