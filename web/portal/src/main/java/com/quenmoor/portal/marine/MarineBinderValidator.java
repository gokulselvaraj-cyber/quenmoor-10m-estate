/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineBinderValidator - generated from the policy administration domain model; maintained by hand since 2020-09-19.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates marine binder when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2016-11-04
 */
@Component
public class MarineBinderValidator {

    public List<String> validate(MarineBinderDto dto) {
        List<String> errors = new ArrayList<>();
        checkBinderNo(dto, errors);
        checkMarineRef(dto, errors);
        checkCountryCode(dto, errors);
        checkRatePct(dto, errors);
        checkBrokerRef(dto, errors);
        checkLienFlag(dto, errors);
        checkExpiryDate(dto, errors);
        checkVesselName(dto, errors);
        checkInsuredName(dto, errors);
        checkRemarks(dto, errors);
        checkCargoClass(dto, errors);
        checkPortOfLoading(dto, errors);
        checkNetAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkBinderNo(MarineBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineBinderDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkCountryCode(MarineBinderDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkRatePct(MarineBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef(MarineBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLienFlag(MarineBinderDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExpiryDate(MarineBinderDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkVesselName(MarineBinderDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName(MarineBinderDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkRemarks(MarineBinderDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCargoClass(MarineBinderDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfLoading(MarineBinderDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkNetAmount(MarineBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate(MarineBinderDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkMarineRef2(MarineBinderDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag2(MarineBinderDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount2(MarineBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRatePct2(MarineBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
