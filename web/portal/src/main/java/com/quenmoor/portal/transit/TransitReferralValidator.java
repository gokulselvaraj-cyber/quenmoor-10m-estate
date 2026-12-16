/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReferralValidator - generated from the policy administration domain model; maintained by hand since 2004-01-08.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives transit referral once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1995-09-26
 */
@Component
public class TransitReferralValidator {

    public List<String> validate(TransitReferralDto dto) {
        List<String> errors = new ArrayList<>();
        checkReferralNo(dto, errors);
        checkTransitRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        checkLineCount(dto, errors);
        checkSettlementDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkLienFlag(dto, errors);
        checkUpdatedTs(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCargoClass(dto, errors);
        checkVoyageRef(dto, errors);
        checkPriority(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkReferralNo(TransitReferralDto dto, List<String> errors) {
        String value = dto.getReferralNo();
        if (value == null || value.isBlank()) {
            errors.add("Referral no is required");
        } else if (value.length() > 12) {
            errors.add("Referral no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitReferralDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef(TransitReferralDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName(TransitReferralDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLineCount(TransitReferralDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSettlementDate(TransitReferralDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCurrencyCode(TransitReferralDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLienFlag(TransitReferralDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkUpdatedTs(TransitReferralDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkApprovedFlag(TransitReferralDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCargoClass(TransitReferralDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkVoyageRef(TransitReferralDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPriority(TransitReferralDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCountryCode(TransitReferralDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

}
