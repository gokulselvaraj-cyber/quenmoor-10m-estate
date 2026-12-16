/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDepotValidator - generated from the policy administration domain model; maintained by hand since 2022-11-27.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates fleet depot for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2009-06-21
 */
@Component
public class FleetDepotValidator {

    public List<String> validate(FleetDepotDto dto) {
        List<String> errors = new ArrayList<>();
        checkDepotNo(dto, errors);
        checkFleetRef(dto, errors);
        checkInsuredName(dto, errors);
        checkTaxAmount(dto, errors);
        checkRemarks(dto, errors);
        checkSurveyorRef(dto, errors);
        checkLienFlag(dto, errors);
        checkPortOfLoading(dto, errors);
        checkEffectiveDate(dto, errors);
        checkGrossAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkSumInsured(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkDepotNo(FleetDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetDepotDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(FleetDepotDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount(FleetDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks(FleetDepotDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef(FleetDepotDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(FleetDepotDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfLoading(FleetDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate(FleetDepotDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount(FleetDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContainerCount(FleetDepotDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSumInsured(FleetDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkExpiryDate(FleetDepotDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPortOfLoading2(FleetDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLienFlag2(FleetDepotDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount2(FleetDepotDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
