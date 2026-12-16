/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageBinderValidator - generated from the policy administration domain model; maintained by hand since 2009-01-11.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates storage binder when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2002-07-08
 */
@Component
public class StorageBinderValidator {

    public List<String> validate(StorageBinderDto dto) {
        List<String> errors = new ArrayList<>();
        checkBinderNo(dto, errors);
        checkStorageRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPerilCode(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkNetAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkVesselName(dto, errors);
        checkCurrencyCode(dto, errors);
        checkRemarks(dto, errors);
        return errors;
    }

    private void checkBinderNo(StorageBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageBinderDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(StorageBinderDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPerilCode(StorageBinderDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLienFlag(StorageBinderDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(StorageBinderDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkNetAmount(StorageBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCargoClass(StorageBinderDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLineCount(StorageBinderDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs(StorageBinderDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfDischarge(StorageBinderDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVesselName(StorageBinderDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCurrencyCode(StorageBinderDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRemarks(StorageBinderDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkBinderNo2(StorageBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkLineCount2(StorageBinderDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBinderNo3(StorageBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkBinderNo4(StorageBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkCargoClass2(StorageBinderDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag2(StorageBinderDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(StorageBinderDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
