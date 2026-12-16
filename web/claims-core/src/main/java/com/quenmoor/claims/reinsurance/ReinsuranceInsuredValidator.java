/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceInsuredValidator - generated from the policy administration domain model; maintained by hand since 2024-02-24.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches reinsurance insured for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2013-05-16
 */
@Component
public class ReinsuranceInsuredValidator {

    public List<String> validate(ReinsuranceInsuredDto dto) {
        List<String> errors = new ArrayList<>();
        checkInsuredNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkNetAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkContactEmail(dto, errors);
        checkUpdatedTs(dto, errors);
        checkApprovedFlag(dto, errors);
        checkRatePct(dto, errors);
        checkRemarks(dto, errors);
        checkVesselName(dto, errors);
        return errors;
    }

    private void checkInsuredNo(ReinsuranceInsuredDto dto, List<String> errors) {
        String value = dto.getInsuredNo();
        if (value == null || value.isBlank()) {
            errors.add("Insured no is required");
        } else if (value.length() > 12) {
            errors.add("Insured no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceInsuredDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkNetAmount(ReinsuranceInsuredDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSurveyorRef(ReinsuranceInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(ReinsuranceInsuredDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContactEmail(ReinsuranceInsuredDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceInsuredDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkApprovedFlag(ReinsuranceInsuredDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRatePct(ReinsuranceInsuredDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRemarks(ReinsuranceInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkVesselName(ReinsuranceInsuredDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
