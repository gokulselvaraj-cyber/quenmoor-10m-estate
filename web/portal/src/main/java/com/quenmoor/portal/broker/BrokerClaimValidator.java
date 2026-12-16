/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerClaimValidator - generated from the policy administration domain model; maintained by hand since 2022-04-13.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates broker claim before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2022-01-24
 */
@Component
public class BrokerClaimValidator {

    public List<String> validate(BrokerClaimDto dto) {
        List<String> errors = new ArrayList<>();
        checkClaimNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkStatusCode(dto, errors);
        checkSumInsured(dto, errors);
        checkGrossAmount(dto, errors);
        checkVoyageRef(dto, errors);
        checkPriority(dto, errors);
        checkVesselName(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPerilCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkClaimNo(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSumInsured(BrokerClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkGrossAmount(BrokerClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVoyageRef(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPriority(BrokerClaimDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkEffectiveDate(BrokerClaimDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPerilCode(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedBy(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(BrokerClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCurrencyCode(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkQuantity(BrokerClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCurrencyCode2(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStatusCode2(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef2(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkClaimNo2(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkPriority2(BrokerClaimDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName2(BrokerClaimDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkQuantity2(BrokerClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDeductibleAmount2(BrokerClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuantity3(BrokerClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
