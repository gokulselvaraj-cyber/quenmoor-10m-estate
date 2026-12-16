/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineVoyageValidator - generated from the policy administration domain model; maintained by hand since 2019-10-11.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on marine voyage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-06-18
 */
@Component
public class MarineVoyageValidator {

    public List<String> validate(MarineVoyageDto dto) {
        List<String> errors = new ArrayList<>();
        checkVoyageNo(dto, errors);
        checkMarineRef(dto, errors);
        checkLineCount(dto, errors);
        checkCountryCode(dto, errors);
        checkPriority(dto, errors);
        checkCargoClass(dto, errors);
        checkPerilCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkTreatyRef(dto, errors);
        checkContactEmail(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkVoyageNo(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkLineCount(MarineVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCountryCode(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPriority(MarineVoyageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCargoClass(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPerilCode(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTaxAmount(MarineVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContainerCount(MarineVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs(MarineVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTreatyRef(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkNetAmount(MarineVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkContainerCount2(MarineVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode2(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTaxAmount2(MarineVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTreatyRef2(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVoyageNo2(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkPriority2(MarineVoyageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs2(MarineVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority3(MarineVoyageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPerilCode3(MarineVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

}
