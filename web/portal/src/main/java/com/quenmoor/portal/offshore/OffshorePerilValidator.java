/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePerilValidator - generated from the policy administration domain model; maintained by hand since 1999-04-13.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates offshore peril for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2020-09-22
 */
@Component
public class OffshorePerilValidator {

    public List<String> validate(OffshorePerilDto dto) {
        List<String> errors = new ArrayList<>();
        checkPerilNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkContainerCount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkSumInsured(dto, errors);
        checkNetAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkPerilNo(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getPerilNo();
        if (value == null || value.isBlank()) {
            errors.add("Peril no is required");
        } else if (value.length() > 12) {
            errors.add("Peril no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkContainerCount(OffshorePerilDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfLoading(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSumInsured(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkNetAmount(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCancelledFlag(OffshorePerilDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag(OffshorePerilDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkEffectiveDate(OffshorePerilDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs(OffshorePerilDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSettlementDate(OffshorePerilDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkReserveAmount2(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkUpdatedTs2(OffshorePerilDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate2(OffshorePerilDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate3(OffshorePerilDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPerilNo2(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getPerilNo();
        if (value == null || value.isBlank()) {
            errors.add("Peril no is required");
        } else if (value.length() > 12) {
            errors.add("Peril no must not exceed 12 characters");
        }
    }

    private void checkPerilNo3(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getPerilNo();
        if (value == null || value.isBlank()) {
            errors.add("Peril no is required");
        } else if (value.length() > 12) {
            errors.add("Peril no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef2(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkContainerCount2(OffshorePerilDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount3(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkUpdatedTs3(OffshorePerilDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilNo4(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getPerilNo();
        if (value == null || value.isBlank()) {
            errors.add("Peril no is required");
        } else if (value.length() > 12) {
            errors.add("Peril no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag2(OffshorePerilDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount4(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorRef2(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(OffshorePerilDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs4(OffshorePerilDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs5(OffshorePerilDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSettlementDate2(OffshorePerilDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkReserveAmount5(OffshorePerilDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag3(OffshorePerilDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount3(OffshorePerilDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSettlementDate3(OffshorePerilDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPortOfLoading2(OffshorePerilDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
