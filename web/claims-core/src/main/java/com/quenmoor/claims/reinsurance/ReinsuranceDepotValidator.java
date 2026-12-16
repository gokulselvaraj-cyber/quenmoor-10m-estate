/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDepotValidator - generated from the policy administration domain model; maintained by hand since 2009-04-26.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts reinsurance depot for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2004-08-19
 */
@Component
public class ReinsuranceDepotValidator {

    public List<String> validate(ReinsuranceDepotDto dto) {
        List<String> errors = new ArrayList<>();
        checkDepotNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkLienFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkPerilCode(dto, errors);
        checkNetAmount(dto, errors);
        checkVesselName(dto, errors);
        checkCreatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCancelledFlag(dto, errors);
        checkQuantity(dto, errors);
        checkRemarks(dto, errors);
        return errors;
    }

    private void checkDepotNo(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(ReinsuranceDepotDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount(ReinsuranceDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorRef(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPerilCode(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkNetAmount(ReinsuranceDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkVesselName(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs(ReinsuranceDepotDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEffectiveDate(ReinsuranceDepotDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCancelledFlag(ReinsuranceDepotDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkQuantity(ReinsuranceDepotDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRemarks(ReinsuranceDepotDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

}
