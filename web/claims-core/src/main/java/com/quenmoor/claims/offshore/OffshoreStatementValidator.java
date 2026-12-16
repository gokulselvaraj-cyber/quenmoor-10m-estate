/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreStatementValidator - generated from the policy administration domain model; maintained by hand since 1999-07-11.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates offshore statement for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1994-06-04
 */
@Component
public class OffshoreStatementValidator {

    public List<String> validate(OffshoreStatementDto dto) {
        List<String> errors = new ArrayList<>();
        checkStatementNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedTs(dto, errors);
        checkPriority(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkStatementNo(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs(OffshoreStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRemarks(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs(OffshoreStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority(OffshoreStatementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkDeductibleAmount(OffshoreStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg(OffshoreStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLineCount(OffshoreStatementDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkOffshoreRef2(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkStatementNo2(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(OffshoreStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkOffshoreRef4(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkRemarks2(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkLineCount2(OffshoreStatementDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs2(OffshoreStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkOffshoreRef5(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg3(OffshoreStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkOffshoreRef6(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs2(OffshoreStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRemarks3(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRemarks4(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRemarks5(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkStatementNo3(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs3(OffshoreStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkStatementNo4(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg4(OffshoreStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPriority2(OffshoreStatementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs3(OffshoreStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority3(OffshoreStatementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs4(OffshoreStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs4(OffshoreStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs5(OffshoreStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs6(OffshoreStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount3(OffshoreStatementDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRemarks6(OffshoreStatementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

}
