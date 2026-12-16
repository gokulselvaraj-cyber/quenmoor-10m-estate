/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRenewalValidator - generated from the policy administration domain model; maintained by hand since 2007-12-26.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives transit renewal when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2022-06-14
 */
@Component
public class TransitRenewalValidator {

    public List<String> validate(TransitRenewalDto dto) {
        List<String> errors = new ArrayList<>();
        checkRenewalNo(dto, errors);
        checkTransitRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkStatusCode(dto, errors);
        checkUpdatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        checkLineCount(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkRenewalNo(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(TransitRenewalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkStatusCode(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs(TransitRenewalDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTaxAmount(TransitRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLineCount(TransitRenewalDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContactEmail(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTaxAmount2(TransitRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSurveyorRef2(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLineCount2(TransitRenewalDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(TransitRenewalDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTaxAmount3(TransitRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRenewalNo2(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode2(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRenewalNo3(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount4(TransitRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkApprovedFlag2(TransitRenewalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTaxAmount5(TransitRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLineCount4(TransitRenewalDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContactEmail3(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag3(TransitRenewalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(TransitRenewalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSurveyorRef3(TransitRenewalDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

}
