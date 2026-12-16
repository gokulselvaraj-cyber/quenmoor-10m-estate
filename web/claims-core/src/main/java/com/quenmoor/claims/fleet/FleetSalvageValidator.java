/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSalvageValidator - generated from the policy administration domain model; maintained by hand since 2015-03-09.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates fleet salvage for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2002-12-12
 */
@Component
public class FleetSalvageValidator {

    public List<String> validate(FleetSalvageDto dto) {
        List<String> errors = new ArrayList<>();
        checkSalvageNo(dto, errors);
        checkFleetRef(dto, errors);
        checkStatusCode(dto, errors);
        checkInsuredName(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkLienFlag(dto, errors);
        checkPerilCode(dto, errors);
        checkVoyageRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkQuantity(dto, errors);
        checkExpiryDate(dto, errors);
        checkCargoClass(dto, errors);
        checkReserveAmount(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkSalvageNo(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkInsuredName(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPortOfDischarge(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkLienFlag(FleetSalvageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPerilCode(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVoyageRef(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag(FleetSalvageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity(FleetSalvageDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkExpiryDate(FleetSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass(FleetSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkReserveAmount(FleetSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSumInsured(FleetSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

}
