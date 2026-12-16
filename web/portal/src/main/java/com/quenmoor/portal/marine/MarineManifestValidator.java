/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineManifestValidator - generated from the policy administration domain model; maintained by hand since 2003-08-27.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates marine manifest after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2018-09-01
 */
@Component
public class MarineManifestValidator {

    public List<String> validate(MarineManifestDto dto) {
        List<String> errors = new ArrayList<>();
        checkManifestNo(dto, errors);
        checkMarineRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkRemarks(dto, errors);
        checkBrokerRef(dto, errors);
        checkCargoClass(dto, errors);
        checkLienFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkNetAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkManifestNo(MarineManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineManifestDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(MarineManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRemarks(MarineManifestDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkBrokerRef(MarineManifestDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCargoClass(MarineManifestDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag(MarineManifestDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount(MarineManifestDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkNetAmount(MarineManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPortOfDischarge(MarineManifestDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkDeductibleAmount(MarineManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag2(MarineManifestDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkRemarks2(MarineManifestDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRemarks3(MarineManifestDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPortOfDischarge2(MarineManifestDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkMarineRef2(MarineManifestDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(MarineManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkManifestNo2(MarineManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge3(MarineManifestDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkNetAmount2(MarineManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkMarineRef3(MarineManifestDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkManifestNo3(MarineManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(MarineManifestDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSettlementDate3(MarineManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContainerCount2(MarineManifestDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
