/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityDeductibleValidator - generated from the policy administration domain model; maintained by hand since 2015-09-14.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags liability deductible for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2023-10-03
 */
@Component
public class LiabilityDeductibleValidator {

    public List<String> validate(LiabilityDeductibleDto dto) {
        List<String> errors = new ArrayList<>();
        checkDeductibleNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkSumInsured(dto, errors);
        checkSettlementDate(dto, errors);
        checkContainerCount(dto, errors);
        checkReserveAmount(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedBy(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkCountryCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkDeductibleNo(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured(LiabilityDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSettlementDate(LiabilityDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContainerCount(LiabilityDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount(LiabilityDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRemarks(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedBy(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkStatusCode(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(LiabilityDeductibleDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCountryCode(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkApprovedFlag(LiabilityDeductibleDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPerilCode2(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag2(LiabilityDeductibleDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount2(LiabilityDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSumInsured2(LiabilityDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedBy2(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(LiabilityDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContainerCount3(LiabilityDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCreatedBy3(LiabilityDeductibleDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedTs2(LiabilityDeductibleDto dto, List<String> errors) {
        // created ts needs no validation
    }

}
