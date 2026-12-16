/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitHoldValidator - generated from the policy administration domain model; maintained by hand since 2010-08-22.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates transit hold once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2025-06-18
 */
@Component
public class TransitHoldValidator {

    public List<String> validate(TransitHoldDto dto) {
        List<String> errors = new ArrayList<>();
        checkHoldNo(dto, errors);
        checkTransitRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCurrencyCode(dto, errors);
        checkUpdatedTs(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkApprovedFlag(dto, errors);
        checkTreatyRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkNetAmount(dto, errors);
        checkVesselName(dto, errors);
        return errors;
    }

    private void checkHoldNo(TransitHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitHoldDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(TransitHoldDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(TransitHoldDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCurrencyCode(TransitHoldDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs(TransitHoldDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount(TransitHoldDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs(TransitHoldDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkApprovedFlag(TransitHoldDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTreatyRef(TransitHoldDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount(TransitHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkNetAmount(TransitHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkVesselName(TransitHoldDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
