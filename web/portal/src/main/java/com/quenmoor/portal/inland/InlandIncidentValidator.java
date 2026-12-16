/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandIncidentValidator - generated from the policy administration domain model; maintained by hand since 2022-12-09.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches inland incident before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2006-01-22
 */
@Component
public class InlandIncidentValidator {

    public List<String> validate(InlandIncidentDto dto) {
        List<String> errors = new ArrayList<>();
        checkIncidentNo(dto, errors);
        checkInlandRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCountryCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkStatusCode(dto, errors);
        checkExpiryDate(dto, errors);
        checkLienFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkRatePct(dto, errors);
        checkCreatedBy(dto, errors);
        checkReserveAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkIncidentNo(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs(InlandIncidentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCountryCode(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfLoading(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkStatusCode(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkExpiryDate(InlandIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLienFlag(InlandIncidentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate(InlandIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRatePct(InlandIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedBy(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkReserveAmount(InlandIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPerilCode(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLineCount(InlandIncidentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkUpdatedTs2(InlandIncidentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInlandRef2(InlandIncidentDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

}
