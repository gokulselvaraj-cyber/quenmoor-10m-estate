/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAllocationValidator - generated from the policy administration domain model; maintained by hand since 2018-11-01.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles reinsurance allocation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2014-02-17
 */
@Component
public class ReinsuranceAllocationValidator {

    public List<String> validate(ReinsuranceAllocationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAllocationNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkLineCount(dto, errors);
        checkPerilCode(dto, errors);
        checkExpiryDate(dto, errors);
        checkSumInsured(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkRemarks(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkAllocationNo(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLineCount(ReinsuranceAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPerilCode(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkExpiryDate(ReinsuranceAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSumInsured(ReinsuranceAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkDeductibleAmount(ReinsuranceAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkRemarks(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkEffectiveDate(ReinsuranceAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLineCount2(ReinsuranceAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRemarks2(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkEffectiveDate2(ReinsuranceAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkAllocationNo2(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkAllocationNo3(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(ReinsuranceAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSumInsured3(ReinsuranceAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks3(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkLineCount3(ReinsuranceAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount4(ReinsuranceAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSumInsured4(ReinsuranceAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSumInsured5(ReinsuranceAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkBrokerRef2(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRemarks4(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkAllocationNo4(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkLineCount5(ReinsuranceAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount6(ReinsuranceAllocationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkAllocationNo5(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(ReinsuranceAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRemarks5(ReinsuranceAllocationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

}
