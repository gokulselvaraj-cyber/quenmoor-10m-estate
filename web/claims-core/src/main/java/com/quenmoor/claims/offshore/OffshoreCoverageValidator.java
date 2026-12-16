/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCoverageValidator - generated from the policy administration domain model; maintained by hand since 1994-03-13.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates offshore coverage when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2002-09-12
 */
@Component
public class OffshoreCoverageValidator {

    public List<String> validate(OffshoreCoverageDto dto) {
        List<String> errors = new ArrayList<>();
        checkCoverageNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkContainerCount(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkStatusCode(dto, errors);
        checkCountryCode(dto, errors);
        checkRatePct(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkCoverageNo(OffshoreCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreCoverageDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(OffshoreCoverageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContainerCount(OffshoreCoverageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLienFlag(OffshoreCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount(OffshoreCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkStatusCode(OffshoreCoverageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCountryCode(OffshoreCoverageDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkRatePct(OffshoreCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSumInsured(OffshoreCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSumInsured2(OffshoreCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRatePct2(OffshoreCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSumInsured3(OffshoreCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode2(OffshoreCoverageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContainerCount2(OffshoreCoverageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
