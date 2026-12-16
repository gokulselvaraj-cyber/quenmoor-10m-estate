/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageDocumentValidator - generated from the policy administration domain model; maintained by hand since 2009-08-28.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles storage document ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2016-10-12
 */
@Component
public class StorageDocumentValidator {

    public List<String> validate(StorageDocumentDto dto) {
        List<String> errors = new ArrayList<>();
        checkDocumentNo(dto, errors);
        checkStorageRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkStatusCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkQuantity(dto, errors);
        checkRemarks(dto, errors);
        checkCountryCode(dto, errors);
        checkVesselName(dto, errors);
        checkNetAmount(dto, errors);
        checkRatePct(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkDocumentNo(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkStatusCode(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPortOfDischarge(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkQuantity(StorageDocumentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRemarks(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCountryCode(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkVesselName(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkNetAmount(StorageDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRatePct(StorageDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLienFlag(StorageDocumentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount2(StorageDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCountryCode2(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfDischarge2(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkRatePct2(StorageDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCountryCode3(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkRemarks2(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRatePct3(StorageDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVesselName2(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkDocumentNo2(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkQuantity2(StorageDocumentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRatePct4(StorageDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkDocumentNo3(StorageDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

}
