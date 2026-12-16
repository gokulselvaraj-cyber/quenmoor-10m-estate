/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRetrocessionValidator - generated from the policy administration domain model; maintained by hand since 1994-10-03.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses offshore retrocession for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2014-05-24
 */
@Component
public class OffshoreRetrocessionValidator {

    public List<String> validate(OffshoreRetrocessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkRetrocessionNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkLienFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        checkQuantity(dto, errors);
        checkPriority(dto, errors);
        checkStatusCode(dto, errors);
        checkSettlementDate(dto, errors);
        checkBrokerRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkRetrocessionNo(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(OffshoreRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag(OffshoreRetrocessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity(OffshoreRetrocessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority(OffshoreRetrocessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatusCode(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSettlementDate(OffshoreRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkBrokerRef(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkDeductibleAmount(OffshoreRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCountryCode(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkSettlementDate2(OffshoreRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkOffshoreRef2(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(OffshoreRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode2(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef2(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkDeductibleAmount2(OffshoreRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuantity2(OffshoreRetrocessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkBrokerRef3(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkApprovedFlag2(OffshoreRetrocessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRetrocessionNo2(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkCountryCode3(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkQuantity3(OffshoreRetrocessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkStatusCode2(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkQuantity4(OffshoreRetrocessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag3(OffshoreRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkBrokerRef4(OffshoreRetrocessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
