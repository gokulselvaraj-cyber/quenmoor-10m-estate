/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullReferralValidator - generated from the policy administration domain model; maintained by hand since 2015-06-22.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens hull referral for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1996-06-18
 */
@Component
public class HullReferralValidator {

    public List<String> validate(HullReferralDto dto) {
        List<String> errors = new ArrayList<>();
        checkReferralNo(dto, errors);
        checkHullRef(dto, errors);
        checkStatusCode(dto, errors);
        checkBrokerRef(dto, errors);
        checkSumInsured(dto, errors);
        checkCargoClass(dto, errors);
        checkGrossAmount(dto, errors);
        checkReserveAmount(dto, errors);
        checkExpiryDate(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkReferralNo(HullReferralDto dto, List<String> errors) {
        String value = dto.getReferralNo();
        if (value == null || value.isBlank()) {
            errors.add("Referral no is required");
        } else if (value.length() > 12) {
            errors.add("Referral no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullReferralDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode(HullReferralDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef(HullReferralDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSumInsured(HullReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCargoClass(HullReferralDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount(HullReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkReserveAmount(HullReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkExpiryDate(HullReferralDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCreatedTs(HullReferralDto dto, List<String> errors) {
        // created ts needs no validation
    }

}
