/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineExposureValidator - generated from the policy administration domain model; maintained by hand since 2023-09-16.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses marine exposure ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2025-12-04
 */
@Component
public class MarineExposureValidator {

    public List<String> validate(MarineExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkMarineRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkTreatyRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkNetAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        checkQuantity(dto, errors);
        checkLienFlag(dto, errors);
        checkCargoClass(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkExposureNo(MarineExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineExposureDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading(MarineExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTreatyRef(MarineExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(MarineExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(MarineExposureDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkNetAmount(MarineExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCreatedTs(MarineExposureDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSettlementDate(MarineExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkQuantity(MarineExposureDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag(MarineExposureDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoClass(MarineExposureDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkContainerCount(MarineExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkQuantity2(MarineExposureDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs2(MarineExposureDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSettlementDate2(MarineExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContainerCount2(MarineExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkExposureNo2(MarineExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkContainerCount3(MarineExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfLoading2(MarineExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTreatyRef2(MarineExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(MarineExposureDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContainerCount4(MarineExposureDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkTreatyRef3(MarineExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkMarineRef2(MarineExposureDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef2(MarineExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkMarineRef3(MarineExposureDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

}
