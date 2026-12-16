/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageHoldValidator - generated from the policy administration domain model; maintained by hand since 2020-02-02.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens storage hold for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2002-09-25
 */
@Component
public class StorageHoldValidator {

    public List<String> validate(StorageHoldDto dto) {
        List<String> errors = new ArrayList<>();
        checkHoldNo(dto, errors);
        checkStorageRef(dto, errors);
        checkNetAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkTreatyRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkInsuredName(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkHoldNo(StorageHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageHoldDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkNetAmount(StorageHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkContactEmail(StorageHoldDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTreatyRef(StorageHoldDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(StorageHoldDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount(StorageHoldDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkInsuredName(StorageHoldDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCancelledFlag(StorageHoldDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCurrencyCode(StorageHoldDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLineCount(StorageHoldDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTreatyRef2(StorageHoldDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLineCount2(StorageHoldDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCurrencyCode2(StorageHoldDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStorageRef2(StorageHoldDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkStorageRef3(StorageHoldDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkCurrencyCode3(StorageHoldDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode4(StorageHoldDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

}
