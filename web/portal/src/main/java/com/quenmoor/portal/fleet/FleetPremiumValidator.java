/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPremiumValidator - generated from the policy administration domain model; maintained by hand since 2004-07-12.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet premium after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1995-08-16
 */
@Component
public class FleetPremiumValidator {

    public List<String> validate(FleetPremiumDto dto) {
        List<String> errors = new ArrayList<>();
        checkPremiumNo(dto, errors);
        checkFleetRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkRemarks(dto, errors);
        checkTreatyRef(dto, errors);
        checkPerilCode(dto, errors);
        checkExpiryDate(dto, errors);
        checkVoyageRef(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedBy(dto, errors);
        checkCargoClass(dto, errors);
        checkCurrencyCode(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkPremiumNo(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(FleetPremiumDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRemarks(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTreatyRef(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPerilCode(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkExpiryDate(FleetPremiumDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkVoyageRef(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVesselName(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(FleetPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedBy(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCargoClass(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCurrencyCode(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRatePct(FleetPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVoyageRef2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs2(FleetPremiumDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRatePct2(FleetPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkUpdatedTs3(FleetPremiumDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs4(FleetPremiumDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef3(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkFleetRef2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs5(FleetPremiumDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCurrencyCode2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPremiumNo2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkRemarks2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedBy2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode3(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRemarks3(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSumInsured2(FleetPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks4(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkUpdatedTs6(FleetPremiumDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRatePct3(FleetPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSumInsured3(FleetPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTreatyRef2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(FleetPremiumDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass2(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass3(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass4(FleetPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
