/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoHoldValidator - generated from the policy administration domain model; maintained by hand since 2016-09-22.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo hold for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1994-08-03
 */
@Component
public class CargoHoldValidator {

    public List<String> validate(CargoHoldDto dto) {
        List<String> errors = new ArrayList<>();
        checkHoldNo(dto, errors);
        checkCargoRef(dto, errors);
        checkContainerCount(dto, errors);
        checkLineCount(dto, errors);
        checkSettlementDate(dto, errors);
        checkRatePct(dto, errors);
        checkCreatedBy(dto, errors);
        checkApprovedFlag(dto, errors);
        checkRemarks(dto, errors);
        checkGrossAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkHoldNo(CargoHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoHoldDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkContainerCount(CargoHoldDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLineCount(CargoHoldDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSettlementDate(CargoHoldDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRatePct(CargoHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedBy(CargoHoldDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(CargoHoldDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRemarks(CargoHoldDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount(CargoHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag(CargoHoldDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCancelledFlag(CargoHoldDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag2(CargoHoldDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoRef2(CargoHoldDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkCargoRef3(CargoHoldDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkRemarks2(CargoHoldDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkApprovedFlag2(CargoHoldDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkHoldNo2(CargoHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag2(CargoHoldDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag3(CargoHoldDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkRemarks3(CargoHoldDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCargoRef4(CargoHoldDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag4(CargoHoldDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

}
