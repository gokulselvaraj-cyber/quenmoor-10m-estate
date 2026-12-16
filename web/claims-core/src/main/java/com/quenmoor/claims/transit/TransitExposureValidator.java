/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitExposureValidator - generated from the policy administration domain model; maintained by hand since 2015-11-15.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens transit exposure for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1994-04-16
 */
@Component
public class TransitExposureValidator {

    public List<String> validate(TransitExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkContainerCount(dto, errors);
        checkQuantity(dto, errors);
        checkPerilCode(dto, errors);
        checkPriority(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCreatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        checkStatusCode(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkExposureNo(TransitExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitExposureDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(TransitExposureDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading(TransitExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount(TransitExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkQuantity(TransitExposureDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPerilCode(TransitExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPriority(TransitExposureDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs(TransitExposureDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossWeightKg(TransitExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs(TransitExposureDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount(TransitExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkStatusCode(TransitExposureDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCountryCode(TransitExposureDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkQuantity2(TransitExposureDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTransitRef2(TransitExposureDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading2(TransitExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount2(TransitExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPriority2(TransitExposureDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkQuantity3(TransitExposureDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTaxAmount2(TransitExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTransitRef3(TransitExposureDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(TransitExposureDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContainerCount3(TransitExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkGrossWeightKg2(TransitExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg3(TransitExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg4(TransitExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTransitRef4(TransitExposureDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkContainerCount4(TransitExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs2(TransitExposureDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExposureNo2(TransitExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading3(TransitExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPerilCode2(TransitExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTransitRef5(TransitExposureDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkQuantity4(TransitExposureDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority3(TransitExposureDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatusCode3(TransitExposureDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading4(TransitExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkExposureNo3(TransitExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

}
