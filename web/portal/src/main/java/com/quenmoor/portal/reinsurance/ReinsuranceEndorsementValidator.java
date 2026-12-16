/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceEndorsementValidator - generated from the policy administration domain model; maintained by hand since 2022-11-02.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on reinsurance endorsement for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1997-06-17
 */
@Component
public class ReinsuranceEndorsementValidator {

    public List<String> validate(ReinsuranceEndorsementDto dto) {
        List<String> errors = new ArrayList<>();
        checkEndorsementNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkStatusCode(dto, errors);
        checkLienFlag(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCargoClass(dto, errors);
        checkRemarks(dto, errors);
        checkSurveyorRef(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkEndorsementNo(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getEndorsementNo();
        if (value == null || value.isBlank()) {
            errors.add("Endorsement no is required");
        } else if (value.length() > 12) {
            errors.add("Endorsement no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceEndorsementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkStatusCode(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLienFlag(ReinsuranceEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfLoading(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCargoClass(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkRemarks(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(ReinsuranceEndorsementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPortOfLoading2(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLienFlag2(ReinsuranceEndorsementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfLoading3(ReinsuranceEndorsementDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
