/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCoverageValidator - generated from the policy administration domain model; maintained by hand since 2001-06-25.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates storage coverage so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2015-03-07
 */
@Component
public class StorageCoverageValidator {

    public List<String> validate(StorageCoverageDto dto) {
        List<String> errors = new ArrayList<>();
        checkCoverageNo(dto, errors);
        checkStorageRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkPerilCode(dto, errors);
        checkQuantity(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkCoverageNo(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkTreatyRef(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkQuantity(StorageCoverageDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag(StorageCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkDeductibleAmount(StorageCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkNetAmount(StorageCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkStorageRef2(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef2(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVoyageRef3(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkStorageRef3(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag2(StorageCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPerilCode2(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTreatyRef2(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkQuantity2(StorageCoverageDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag3(StorageCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyRef3(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPerilCode3(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkContactEmail2(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLienFlag4(StorageCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag5(StorageCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyRef4(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkQuantity3(StorageCoverageDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity4(StorageCoverageDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCoverageNo2(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkLienFlag6(StorageCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyRef5(StorageCoverageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

}
