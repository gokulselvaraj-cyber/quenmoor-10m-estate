/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInsuredValidator - generated from the policy administration domain model; maintained by hand since 1997-08-09.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags storage insured for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2000-12-04
 */
@Component
public class StorageInsuredValidator {

    public List<String> validate(StorageInsuredDto dto) {
        List<String> errors = new ArrayList<>();
        checkInsuredNo(dto, errors);
        checkStorageRef(dto, errors);
        checkRemarks(dto, errors);
        checkContainerCount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkQuantity(dto, errors);
        checkCountryCode(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkInsuredNo(StorageInsuredDto dto, List<String> errors) {
        String value = dto.getInsuredNo();
        if (value == null || value.isBlank()) {
            errors.add("Insured no is required");
        } else if (value.length() > 12) {
            errors.add("Insured no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageInsuredDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkRemarks(StorageInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount(StorageInsuredDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs(StorageInsuredDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkQuantity(StorageInsuredDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCountryCode(StorageInsuredDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLienFlag(StorageInsuredDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(StorageInsuredDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
