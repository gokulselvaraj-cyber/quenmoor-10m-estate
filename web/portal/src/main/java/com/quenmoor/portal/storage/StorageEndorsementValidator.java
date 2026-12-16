/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageEndorsementValidator - generated from the policy administration domain model; maintained by hand since 1996-05-12.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches storage endorsement once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2023-03-17
 */
@Component
public class StorageEndorsementValidator {

    public List<String> validate(StorageEndorsementDto dto) {
        List<String> errors = new ArrayList<>();
        checkEndorsementNo(dto, errors);
        checkStorageRef(dto, errors);
        checkLienFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        checkReserveAmount(dto, errors);
        checkVesselName(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCreatedTs(dto, errors);
        checkBrokerRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkEndorsementNo(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(StorageEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCurrencyCode(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount(StorageEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkVesselName(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfLoading(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(StorageEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkBrokerRef(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkApprovedFlag(StorageEndorsementDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority(StorageEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag2(StorageEndorsementDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkBrokerRef2(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPriority2(StorageEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName2(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPriority3(StorageEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName3(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkEndorsementNo2(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag3(StorageEndorsementDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPortOfLoading2(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPriority4(StorageEndorsementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBrokerRef3(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkBrokerRef4(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkEndorsementNo3(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs2(StorageEndorsementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEndorsementNo4(StorageEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(StorageEndorsementDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

}
