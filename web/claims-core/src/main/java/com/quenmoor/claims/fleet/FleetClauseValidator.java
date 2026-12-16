/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetClauseValidator - generated from the policy administration domain model; maintained by hand since 2019-03-19.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet clause for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2020-12-11
 */
@Component
public class FleetClauseValidator {

    public List<String> validate(FleetClauseDto dto) {
        List<String> errors = new ArrayList<>();
        checkClauseNo(dto, errors);
        checkFleetRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkInsuredName(dto, errors);
        checkQuantity(dto, errors);
        checkVesselName(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLineCount(dto, errors);
        checkStatusCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedTs(dto, errors);
        checkContainerCount(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkClauseNo(FleetClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetClauseDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(FleetClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkInsuredName(FleetClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkQuantity(FleetClauseDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName(FleetClauseDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCancelledFlag(FleetClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLineCount(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkStatusCode(FleetClauseDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPortOfDischarge(FleetClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(FleetClauseDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContainerCount(FleetClauseDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkApprovedFlag(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag2(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkInsuredName2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedTs2(FleetClauseDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkStatusCode2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkClauseNo2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkStatusCode3(FleetClauseDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLineCount2(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkApprovedFlag3(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLineCount4(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVesselName2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkFleetRef2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode3(FleetClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs3(FleetClauseDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCancelledFlag2(FleetClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContainerCount2(FleetClauseDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkApprovedFlag4(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount3(FleetClauseDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLineCount5(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkClauseNo3(FleetClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag5(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkStatusCode4(FleetClauseDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkClauseNo4(FleetClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag3(FleetClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkQuantity2(FleetClauseDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCurrencyCode4(FleetClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContainerCount4(FleetClauseDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfDischarge2(FleetClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkClauseNo5(FleetClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge3(FleetClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs4(FleetClauseDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkApprovedFlag6(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCurrencyCode5(FleetClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLineCount6(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCurrencyCode6(FleetClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkApprovedFlag7(FleetClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLineCount7(FleetClauseDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

}
