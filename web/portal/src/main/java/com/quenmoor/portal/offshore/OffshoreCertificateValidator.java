/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCertificateValidator - generated from the policy administration domain model; maintained by hand since 2002-09-21.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on offshore certificate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2022-09-12
 */
@Component
public class OffshoreCertificateValidator {

    public List<String> validate(OffshoreCertificateDto dto) {
        List<String> errors = new ArrayList<>();
        checkCertificateNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkVesselName(dto, errors);
        checkCreatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkUpdatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkCertificateNo(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkTaxAmount(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkVesselName(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCargoClass(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs(OffshoreCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkReserveAmount(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRatePct(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVesselName2(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs2(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct2(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkReserveAmount2(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCreatedTs3(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVesselName3(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkDeductibleAmount2(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs2(OffshoreCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCargoClass2(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCertificateNo2(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount3(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount4(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkOffshoreRef2(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkCreatedTs4(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount3(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRatePct3(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedTs5(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs3(OffshoreCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVesselName4(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs6(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount4(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkDeductibleAmount5(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs4(OffshoreCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRatePct4(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRatePct5(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkOffshoreRef3(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkRatePct6(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTaxAmount2(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount3(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs7(OffshoreCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount4(OffshoreCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCertificateNo3(OffshoreCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

}
