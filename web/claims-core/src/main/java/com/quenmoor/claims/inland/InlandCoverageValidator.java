/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCoverageValidator - generated from the policy administration domain model; maintained by hand since 2022-10-17.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles inland coverage once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2003-05-16
 */
@Component
public class InlandCoverageValidator {

    public List<String> validate(InlandCoverageDto dto) {
        List<String> errors = new ArrayList<>();
        checkCoverageNo(dto, errors);
        checkInlandRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkSettlementDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedBy(dto, errors);
        checkPerilCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkPriority(dto, errors);
        checkInsuredName(dto, errors);
        checkVesselName(dto, errors);
        return errors;
    }

    private void checkCoverageNo(InlandCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandCoverageDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(InlandCoverageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSettlementDate(InlandCoverageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkUpdatedTs(InlandCoverageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedBy(InlandCoverageDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPerilCode(InlandCoverageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag(InlandCoverageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTaxAmount(InlandCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority(InlandCoverageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkInsuredName(InlandCoverageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkVesselName(InlandCoverageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
