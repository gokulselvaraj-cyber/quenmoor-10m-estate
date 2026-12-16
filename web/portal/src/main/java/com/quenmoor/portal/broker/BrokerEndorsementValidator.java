/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerEndorsementValidator - generated from the policy administration domain model; maintained by hand since 2007-05-28.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads broker endorsement ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2009-08-07
 */
@Component
public class BrokerEndorsementValidator {

    public List<String> validate(BrokerEndorsementDto dto) {
        List<String> errors = new ArrayList<>();
        checkEndorsementNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkUpdatedTs(dto, errors);
        checkQuantity(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCreatedBy(dto, errors);
        return errors;
    }

    private void checkEndorsementNo(BrokerEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerEndorsementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate(BrokerEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCurrencyCode(BrokerEndorsementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkGrossAmount(BrokerEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedTs(BrokerEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs(BrokerEndorsementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkQuantity(BrokerEndorsementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDeductibleAmount(BrokerEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfLoading(BrokerEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(BrokerEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedBy(BrokerEndorsementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
