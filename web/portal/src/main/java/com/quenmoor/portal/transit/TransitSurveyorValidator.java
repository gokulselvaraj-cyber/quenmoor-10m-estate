/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSurveyorValidator - generated from the policy administration domain model; maintained by hand since 2004-01-25.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates transit surveyor when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1998-02-10
 */
@Component
public class TransitSurveyorValidator {

    public List<String> validate(TransitSurveyorDto dto) {
        List<String> errors = new ArrayList<>();
        checkSurveyorNo(dto, errors);
        checkTransitRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkRatePct(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPerilCode(dto, errors);
        checkLineCount(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkSurveyorNo(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkRatePct(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkGrossAmount(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(TransitSurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLineCount(TransitSurveyorDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCountryCode(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPerilCode2(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct2(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTransitRef2(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode2(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkGrossAmount2(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossAmount3(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSurveyorNo2(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(TransitSurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCountryCode3(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPerilCode3(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLineCount2(TransitSurveyorDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkGrossAmount4(TransitSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSurveyorNo3(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkSurveyorNo4(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag3(TransitSurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode4(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSurveyorNo5(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkPerilCode5(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLineCount3(TransitSurveyorDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPerilCode6(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTransitRef3(TransitSurveyorDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkLineCount4(TransitSurveyorDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

}
