/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePremiumValidator - generated from the policy administration domain model; maintained by hand since 2018-05-06.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags storage premium when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1997-09-25
 */
@Component
public class StoragePremiumValidator {

    public List<String> validate(StoragePremiumDto dto) {
        List<String> errors = new ArrayList<>();
        checkPremiumNo(dto, errors);
        checkStorageRef(dto, errors);
        checkRemarks(dto, errors);
        checkQuantity(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkContainerCount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkBrokerRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkPremiumNo(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkRemarks(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkQuantity(StoragePremiumDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossWeightKg(StoragePremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContainerCount(StoragePremiumDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkDeductibleAmount(StoragePremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfDischarge(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkBrokerRef(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCurrencyCode(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag(StoragePremiumDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkBrokerRef2(StoragePremiumDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
