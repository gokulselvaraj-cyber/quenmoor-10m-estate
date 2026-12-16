/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPolicyValidator - generated from the policy administration domain model; maintained by hand since 1995-09-06.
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
 * Component that archives liability policy for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1994-04-20
 */
@Component
public class LiabilityPolicyValidator {

    public List<String> validate(LiabilityPolicyDto dto) {
        List<String> errors = new ArrayList<>();
        checkPolicyNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkUpdatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkVoyageRef(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkPolicyNo(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(LiabilityPolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSurveyorRef(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkApprovedFlag(LiabilityPolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs(LiabilityPolicyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate(LiabilityPolicyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVoyageRef(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLineCount(LiabilityPolicyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs(LiabilityPolicyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfLoading(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkVoyageRef2(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCurrencyCode2(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLiabilityRef2(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef3(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef3(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag2(LiabilityPolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPolicyNo2(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(LiabilityPolicyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkApprovedFlag3(LiabilityPolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLineCount2(LiabilityPolicyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLiabilityRef4(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate2(LiabilityPolicyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLiabilityRef5(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkPolicyNo3(LiabilityPolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(LiabilityPolicyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs3(LiabilityPolicyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs2(LiabilityPolicyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs4(LiabilityPolicyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs5(LiabilityPolicyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount3(LiabilityPolicyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

}
