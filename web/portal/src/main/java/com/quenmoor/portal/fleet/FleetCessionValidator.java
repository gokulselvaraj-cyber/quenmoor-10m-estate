/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCessionValidator - generated from the policy administration domain model; maintained by hand since 1996-07-21.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates fleet cession for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1996-06-04
 */
@Component
public class FleetCessionValidator {

    public List<String> validate(FleetCessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCessionNo(dto, errors);
        checkFleetRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCancelledFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCreatedTs(dto, errors);
        checkNetAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkTreatyRef(dto, errors);
        checkRemarks(dto, errors);
        checkQuantity(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossAmount(dto, errors);
        return errors;
    }

    private void checkCessionNo(FleetCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetCessionDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCancelledFlag(FleetCessionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkApprovedFlag(FleetCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPortOfLoading(FleetCessionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(FleetCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkNetAmount(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSumInsured(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTreatyRef(FleetCessionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkRemarks(FleetCessionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkQuantity(FleetCessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag(FleetCessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkFleetRef2(FleetCessionDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkCessionNo2(FleetCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkQuantity2(FleetCessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossWeightKg2(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag2(FleetCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCessionNo3(FleetCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount2(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag2(FleetCessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(FleetCessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount3(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkNetAmount2(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkApprovedFlag3(FleetCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(FleetCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRemarks2(FleetCessionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs2(FleetCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg3(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCessionNo4(FleetCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(FleetCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkQuantity3(FleetCessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag2(FleetCessionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCessionNo5(FleetCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

}
