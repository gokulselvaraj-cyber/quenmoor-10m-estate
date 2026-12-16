/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRateValidator - generated from the policy administration domain model; maintained by hand since 2010-03-26.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts liability rate once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1997-05-21
 */
@Component
public class LiabilityRateValidator {

    public List<String> validate(LiabilityRateDto dto) {
        List<String> errors = new ArrayList<>();
        checkRateNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkVesselName(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCurrencyCode(dto, errors);
        checkContactEmail(dto, errors);
        checkContainerCount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkRatePct(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkRateNo(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkVesselName(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfLoading(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCurrencyCode(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContactEmail(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContainerCount(LiabilityRateDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs(LiabilityRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossWeightKg(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkNetAmount(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContactEmail2(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail3(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLiabilityRef2(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkRateNo2(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(LiabilityRateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfLoading2(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading3(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg3(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkNetAmount2(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPortOfLoading4(LiabilityRateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRatePct2(LiabilityRateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
