/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLineslipValidator - generated from the policy administration domain model; maintained by hand since 2020-04-15.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches storage lineslip for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2008-06-27
 */
@Component
public class StorageLineslipValidator {

    public List<String> validate(StorageLineslipDto dto) {
        List<String> errors = new ArrayList<>();
        checkLineslipNo(dto, errors);
        checkStorageRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkRatePct(dto, errors);
        checkLineCount(dto, errors);
        checkBrokerRef(dto, errors);
        checkPriority(dto, errors);
        checkPortOfLoading(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkNetAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkLineslipNo(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs(StorageLineslipDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLineCount(StorageLineslipDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBrokerRef(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPriority(StorageLineslipDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfLoading(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkNetAmount(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkUpdatedTs(StorageLineslipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTaxAmount2(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLineCount2(StorageLineslipDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineslipNo2(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkLineslipNo3(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkNetAmount2(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkBrokerRef2(StorageLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkUpdatedTs2(StorageLineslipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRatePct2(StorageLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
