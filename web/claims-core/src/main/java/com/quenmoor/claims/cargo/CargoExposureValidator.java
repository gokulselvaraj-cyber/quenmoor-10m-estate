/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoExposureValidator - generated from the policy administration domain model; maintained by hand since 2025-09-17.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts cargo exposure for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2020-07-02
 */
@Component
public class CargoExposureValidator {

    public List<String> validate(CargoExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkCargoRef(dto, errors);
        checkContactEmail(dto, errors);
        checkPerilCode(dto, errors);
        checkSettlementDate(dto, errors);
        checkSumInsured(dto, errors);
        checkNetAmount(dto, errors);
        checkExpiryDate(dto, errors);
        checkRatePct(dto, errors);
        checkRemarks(dto, errors);
        checkTreatyRef(dto, errors);
        return errors;
    }

    private void checkExposureNo(CargoExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoExposureDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail(CargoExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPerilCode(CargoExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSettlementDate(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkNetAmount(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkExpiryDate(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkRatePct(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRemarks(CargoExposureDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTreatyRef(CargoExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef2(CargoExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCargoRef2(CargoExposureDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef3(CargoExposureDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkNetAmount2(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPerilCode2(CargoExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRemarks2(CargoExposureDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRatePct2(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRatePct3(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSettlementDate2(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRatePct4(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkExpiryDate3(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkExpiryDate4(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkNetAmount3(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPerilCode3(CargoExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSettlementDate3(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkExpiryDate5(CargoExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkNetAmount4(CargoExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

}
