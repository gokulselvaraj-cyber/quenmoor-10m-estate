/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityEndorsementValidator - generated from the policy administration domain model; maintained by hand since 2015-09-16.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches liability endorsement for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2007-07-04
 */
@Component
public class LiabilityEndorsementValidator {

    public List<String> validate(LiabilityEndorsementDto dto) {
        List<String> errors = new ArrayList<>();
        checkEndorsementNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkInsuredName(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedBy(dto, errors);
        checkNetAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkSettlementDate(dto, errors);
        checkStatusCode(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkEndorsementNo(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkRemarks(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedBy(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkNetAmount(LiabilityEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCountryCode(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCancelledFlag(LiabilityEndorsementDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSettlementDate(LiabilityEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkStatusCode(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkEffectiveDate(LiabilityEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLiabilityRef2(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag2(LiabilityEndorsementDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkEndorsementNo2(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkEndorsementNo3(LiabilityEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

}
