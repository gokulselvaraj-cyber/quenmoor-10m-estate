/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLimitValidator - generated from the policy administration domain model; maintained by hand since 1997-06-05.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on fleet limit for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2003-10-04
 */
@Component
public class FleetLimitValidator {

    public List<String> validate(FleetLimitDto dto) {
        List<String> errors = new ArrayList<>();
        checkLimitNo(dto, errors);
        checkFleetRef(dto, errors);
        checkCargoClass(dto, errors);
        checkInsuredName(dto, errors);
        checkTreatyRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkCountryCode(dto, errors);
        checkQuantity(dto, errors);
        checkVesselName(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkLimitNo(FleetLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetLimitDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass(FleetLimitDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkInsuredName(FleetLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTreatyRef(FleetLimitDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(FleetLimitDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCountryCode(FleetLimitDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkQuantity(FleetLimitDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName(FleetLimitDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfDischarge(FleetLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag(FleetLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag(FleetLimitDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCurrencyCode(FleetLimitDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkQuantity2(FleetLimitDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTreatyRef2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCancelledFlag2(FleetLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVesselName2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCargoClass2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCancelledFlag3(FleetLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLimitNo2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(FleetLimitDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkInsuredName2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate2(FleetLimitDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkInsuredName3(FleetLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate3(FleetLimitDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkFleetRef2(FleetLimitDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkQuantity3(FleetLimitDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag4(FleetLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag5(FleetLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVesselName3(FleetLimitDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkTreatyRef3(FleetLimitDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkFleetRef3(FleetLimitDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

}
