/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCoverageValidator - generated from the policy administration domain model; maintained by hand since 2009-06-24.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet coverage for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1999-04-07
 */
@Component
public class FleetCoverageValidator {

    public List<String> validate(FleetCoverageDto dto) {
        List<String> errors = new ArrayList<>();
        checkCoverageNo(dto, errors);
        checkFleetRef(dto, errors);
        checkLienFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkPortOfLoading(dto, errors);
        checkTaxAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkSurveyorRef(dto, errors);
        checkInsuredName(dto, errors);
        checkContactEmail(dto, errors);
        checkUpdatedTs(dto, errors);
        checkPriority(dto, errors);
        checkRemarks(dto, errors);
        return errors;
    }

    private void checkCoverageNo(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag(FleetCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate(FleetCoverageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPortOfLoading(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSumInsured(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSurveyorRef(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContactEmail(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkUpdatedTs(FleetCoverageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority(FleetCoverageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRemarks(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSettlementDate2(FleetCoverageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCoverageNo2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSurveyorRef2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkFleetRef2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs2(FleetCoverageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTaxAmount2(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContactEmail2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfLoading2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContactEmail3(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfLoading3(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContactEmail4(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkRemarks2(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSumInsured2(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail5(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfLoading4(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLienFlag2(FleetCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail6(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkUpdatedTs3(FleetCoverageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRemarks3(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCoverageNo3(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading5(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCoverageNo4(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkInsuredName3(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount3(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSumInsured3(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkInsuredName4(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount4(FleetCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks4(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkFleetRef3(FleetCoverageDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

}
