/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoReferralValidator - generated from the policy administration domain model; maintained by hand since 2015-02-16.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches cargo referral once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2023-05-07
 */
@Component
public class CargoReferralValidator {

    public List<String> validate(CargoReferralDto dto) {
        List<String> errors = new ArrayList<>();
        checkReferralNo(dto, errors);
        checkCargoRef(dto, errors);
        checkPriority(dto, errors);
        checkRemarks(dto, errors);
        checkUpdatedTs(dto, errors);
        checkInsuredName(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkStatusCode(dto, errors);
        checkSumInsured(dto, errors);
        checkBrokerRef(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkReferralNo(CargoReferralDto dto, List<String> errors) {
        String value = dto.getReferralNo();
        if (value == null || value.isBlank()) {
            errors.add("Referral no is required");
        } else if (value.length() > 12) {
            errors.add("Referral no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoReferralDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkPriority(CargoReferralDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRemarks(CargoReferralDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkUpdatedTs(CargoReferralDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInsuredName(CargoReferralDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag(CargoReferralDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag(CargoReferralDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkStatusCode(CargoReferralDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSumInsured(CargoReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkBrokerRef(CargoReferralDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRatePct(CargoReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLienFlag2(CargoReferralDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkRatePct2(CargoReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
