/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCertificateValidator - generated from the policy administration domain model; maintained by hand since 2011-02-08.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts hull certificate when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-12-12
 */
@Component
public class HullCertificateValidator {

    public List<String> validate(HullCertificateDto dto) {
        List<String> errors = new ArrayList<>();
        checkCertificateNo(dto, errors);
        checkHullRef(dto, errors);
        checkContainerCount(dto, errors);
        checkExpiryDate(dto, errors);
        checkReserveAmount(dto, errors);
        checkPriority(dto, errors);
        checkUpdatedTs(dto, errors);
        checkLienFlag(dto, errors);
        checkVesselName(dto, errors);
        checkPortOfLoading(dto, errors);
        checkLineCount(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkCertificateNo(HullCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullCertificateDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkContainerCount(HullCertificateDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkExpiryDate(HullCertificateDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkReserveAmount(HullCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority(HullCertificateDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs(HullCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLienFlag(HullCertificateDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVesselName(HullCertificateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfLoading(HullCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLineCount(HullCertificateDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCurrencyCode(HullCertificateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs2(HullCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount2(HullCertificateDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContainerCount2(HullCertificateDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfLoading2(HullCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading3(HullCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPriority2(HullCertificateDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfLoading4(HullCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkReserveAmount2(HullCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPortOfLoading5(HullCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCertificateNo2(HullCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkCertificateNo3(HullCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(HullCertificateDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

}
