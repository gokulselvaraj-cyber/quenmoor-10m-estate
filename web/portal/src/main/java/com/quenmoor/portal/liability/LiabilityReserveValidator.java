/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityReserveValidator - generated from the policy administration domain model; maintained by hand since 2021-04-05.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates liability reserve so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1995-07-15
 */
@Component
public class LiabilityReserveValidator {

    public List<String> validate(LiabilityReserveDto dto) {
        List<String> errors = new ArrayList<>();
        checkReserveNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkNetAmount(dto, errors);
        checkRemarks(dto, errors);
        checkGrossAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkReserveNo(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkNetAmount(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRemarks(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPerilCode(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag(LiabilityReserveDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass2(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount2(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCargoClass3(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass4(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass5(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSettlementDate2(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkLiabilityRef2(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate3(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossAmount3(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkNetAmount2(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRemarks2(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPerilCode2(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLiabilityRef3(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkReserveNo2(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(LiabilityReserveDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode3(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSettlementDate4(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossAmount4(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkReserveNo3(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef4(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkReserveNo4(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkSettlementDate5(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate6(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass6(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLiabilityRef5(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef6(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkPerilCode4(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRemarks3(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount5(LiabilityReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkRemarks4(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCargoClass7(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkReserveNo5(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkCargoClass8(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass9(LiabilityReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSettlementDate7(LiabilityReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
