/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetQuoteValidator - generated from the policy administration domain model; maintained by hand since 2001-11-01.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet quote when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-01-05
 */
@Component
public class FleetQuoteValidator {

    public List<String> validate(FleetQuoteDto dto) {
        List<String> errors = new ArrayList<>();
        checkQuoteNo(dto, errors);
        checkFleetRef(dto, errors);
        checkLineCount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedTs(dto, errors);
        checkRatePct(dto, errors);
        checkLienFlag(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkQuoteNo(FleetQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetQuoteDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(FleetQuoteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkGrossWeightKg(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkUpdatedTs(FleetQuoteDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs(FleetQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLienFlag(FleetQuoteDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLienFlag2(FleetQuoteDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuoteNo2(FleetQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkLineCount2(FleetQuoteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(FleetQuoteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount4(FleetQuoteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs2(FleetQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag3(FleetQuoteDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedTs3(FleetQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg3(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct2(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkGrossWeightKg4(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkFleetRef2(FleetQuoteDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkQuoteNo3(FleetQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkLineCount5(FleetQuoteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs4(FleetQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount6(FleetQuoteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkGrossWeightKg5(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs5(FleetQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs2(FleetQuoteDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossWeightKg6(FleetQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkFleetRef3(FleetQuoteDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

}
