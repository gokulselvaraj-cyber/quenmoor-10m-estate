/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceReconciliationValidator - generated from the policy administration domain model; maintained by hand since 2025-02-05.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses reinsurance reconciliation for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-10-06
 */
@Component
public class ReinsuranceReconciliationValidator {

    public List<String> validate(ReinsuranceReconciliationDto dto) {
        List<String> errors = new ArrayList<>();
        checkReconciliationNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkRatePct(dto, errors);
        checkStatusCode(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPerilCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkReconciliationNo(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkInsuredName(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkUpdatedTs(ReinsuranceReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkReserveAmount(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRatePct(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStatusCode(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPerilCode(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag(ReinsuranceReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount(ReinsuranceReconciliationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkUpdatedTs2(ReinsuranceReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs3(ReinsuranceReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkReconciliationNo2(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkReconciliationNo3(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRatePct2(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStatusCode3(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount2(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkLineCount2(ReinsuranceReconciliationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRatePct3(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLienFlag2(ReinsuranceReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(ReinsuranceReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount3(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount4(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReconciliationNo4(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkRatePct4(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCancelledFlag2(ReinsuranceReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkStatusCode4(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRatePct5(ReinsuranceReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStatusCode5(ReinsuranceReconciliationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
