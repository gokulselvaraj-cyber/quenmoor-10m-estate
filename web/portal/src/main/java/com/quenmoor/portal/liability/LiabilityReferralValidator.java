/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityReferralValidator - generated from the policy administration domain model; maintained by hand since 2021-08-15.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates liability referral for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2006-08-26
 */
@Component
public class LiabilityReferralValidator {

    public List<String> validate(LiabilityReferralDto dto) {
        List<String> errors = new ArrayList<>();
        checkReferralNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkPerilCode(dto, errors);
        checkLienFlag(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkSurveyorRef(dto, errors);
        checkLineCount(dto, errors);
        checkTreatyRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkQuantity(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkReferralNo(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getReferralNo();
        if (value == null || value.isBlank()) {
            errors.add("Referral no is required");
        } else if (value.length() > 12) {
            errors.add("Referral no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLienFlag(LiabilityReferralDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfDischarge(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(LiabilityReferralDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTreatyRef(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(LiabilityReferralDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuantity(LiabilityReferralDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPortOfLoading(LiabilityReferralDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
