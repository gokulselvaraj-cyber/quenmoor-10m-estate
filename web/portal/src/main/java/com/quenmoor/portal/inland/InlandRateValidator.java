/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRateValidator - generated from the policy administration domain model; maintained by hand since 2020-10-21.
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
 * Component that archives inland rate after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1998-11-27
 */
@Component
public class InlandRateValidator {

    public List<String> validate(InlandRateDto dto) {
        List<String> errors = new ArrayList<>();
        checkRateNo(dto, errors);
        checkInlandRef(dto, errors);
        checkContactEmail(dto, errors);
        checkSettlementDate(dto, errors);
        checkPriority(dto, errors);
        checkRatePct(dto, errors);
        checkCancelledFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkPerilCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkTaxAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkRateNo(InlandRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandRateDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail(InlandRateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSettlementDate(InlandRateDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPriority(InlandRateDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRatePct(InlandRateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCancelledFlag(InlandRateDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkApprovedFlag(InlandRateDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkInsuredName(InlandRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPerilCode(InlandRateDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPortOfLoading(InlandRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount(InlandRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkBrokerRef(InlandRateDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkUpdatedTs(InlandRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInsuredName2(InlandRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContactEmail2(InlandRateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag2(InlandRateDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName3(InlandRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCancelledFlag3(InlandRateDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkApprovedFlag2(InlandRateDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs2(InlandRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkBrokerRef2(InlandRateDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkTaxAmount2(InlandRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority2(InlandRateDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkInsuredName4(InlandRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
