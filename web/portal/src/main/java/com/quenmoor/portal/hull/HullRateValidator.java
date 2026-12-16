/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRateValidator - generated from the policy administration domain model; maintained by hand since 2000-10-12.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives hull rate for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2021-04-10
 */
@Component
public class HullRateValidator {

    public List<String> validate(HullRateDto dto) {
        List<String> errors = new ArrayList<>();
        checkRateNo(dto, errors);
        checkHullRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkCountryCode(dto, errors);
        checkUpdatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkVesselName(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkRateNo(HullRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullRateDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkTreatyRef(HullRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode(HullRateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkUpdatedTs(HullRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate(HullRateDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVesselName(HullRateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkGrossWeightKg(HullRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPortOfLoading(HullRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkUpdatedTs2(HullRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVesselName2(HullRateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfLoading2(HullRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate2(HullRateDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate3(HullRateDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVesselName3(HullRateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVesselName4(HullRateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfLoading3(HullRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTreatyRef2(HullRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef3(HullRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkHullRef2(HullRateDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkTreatyRef4(HullRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef5(HullRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs3(HullRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

}
