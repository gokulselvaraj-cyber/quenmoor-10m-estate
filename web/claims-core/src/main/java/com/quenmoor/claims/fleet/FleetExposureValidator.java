/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetExposureValidator - generated from the policy administration domain model; maintained by hand since 1997-09-23.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses fleet exposure for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2004-05-09
 */
@Component
public class FleetExposureValidator {

    public List<String> validate(FleetExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkFleetRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkSettlementDate(dto, errors);
        checkInsuredName(dto, errors);
        checkCreatedTs(dto, errors);
        checkContactEmail(dto, errors);
        checkTreatyRef(dto, errors);
        checkVesselName(dto, errors);
        checkApprovedFlag(dto, errors);
        checkRatePct(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkExposureNo(FleetExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetExposureDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate(FleetExposureDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSettlementDate(FleetExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkInsuredName(FleetExposureDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedTs(FleetExposureDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContactEmail(FleetExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTreatyRef(FleetExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVesselName(FleetExposureDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkApprovedFlag(FleetExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRatePct(FleetExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkExpiryDate(FleetExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

}
