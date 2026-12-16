/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetTreatyValidator - generated from the policy administration domain model; maintained by hand since 1999-04-05.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves fleet treaty for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2018-04-13
 */
@Component
public class FleetTreatyValidator {

    public List<String> validate(FleetTreatyDto dto) {
        List<String> errors = new ArrayList<>();
        checkTreatyNo(dto, errors);
        checkFleetRef(dto, errors);
        checkPriority(dto, errors);
        checkUpdatedTs(dto, errors);
        checkStatusCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkLienFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkRemarks(dto, errors);
        return errors;
    }

    private void checkTreatyNo(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkPriority(FleetTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs(FleetTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkStatusCode(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCargoClass(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag(FleetTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRemarks(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkReserveAmount2(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkFleetRef2(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag2(FleetTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoClass2(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag3(FleetTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyNo2(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkLienFlag4(FleetTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkUpdatedTs2(FleetTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTaxAmount2(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks2(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkReserveAmount3(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkStatusCode2(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkStatusCode3(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkFleetRef3(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkPriority2(FleetTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLienFlag5(FleetTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount3(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkReserveAmount4(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTaxAmount4(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkStatusCode4(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPriority3(FleetTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRemarks3(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkUpdatedTs3(FleetTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs4(FleetTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLienFlag6(FleetTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkUpdatedTs5(FleetTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkFleetRef4(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkTreatyNo3(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkStatusCode5(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRemarks4(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPriority4(FleetTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCargoClass3(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkFleetRef5(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount5(FleetTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRemarks5(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkFleetRef6(FleetTreatyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

}
