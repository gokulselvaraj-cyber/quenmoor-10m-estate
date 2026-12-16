/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCommissionValidator - generated from the policy administration domain model; maintained by hand since 1997-04-18.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts offshore commission ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2023-02-16
 */
@Component
public class OffshoreCommissionValidator {

    public List<String> validate(OffshoreCommissionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCommissionNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkUpdatedTs(dto, errors);
        checkTreatyRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkCommissionNo(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedTs(OffshoreCommissionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTreatyRef(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(OffshoreCommissionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSurveyorRef(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(OffshoreCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount2(OffshoreCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkDeductibleAmount2(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedTs2(OffshoreCommissionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTreatyRef2(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount3(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCommissionNo2(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount4(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLineCount3(OffshoreCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount4(OffshoreCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkDeductibleAmount5(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs2(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCommissionNo3(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkLineCount5(OffshoreCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCancelledFlag2(OffshoreCommissionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLineCount6(OffshoreCommissionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs3(OffshoreCommissionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs3(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCancelledFlag3(OffshoreCommissionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCommissionNo4(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount6(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs4(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCommissionNo5(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs5(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs6(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTreatyRef3(OffshoreCommissionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount7(OffshoreCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs7(OffshoreCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

}
