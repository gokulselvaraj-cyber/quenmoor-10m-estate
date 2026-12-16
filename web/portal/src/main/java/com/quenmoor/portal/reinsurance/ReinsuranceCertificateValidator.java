/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCertificateValidator - generated from the policy administration domain model; maintained by hand since 2007-12-27.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on reinsurance certificate before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2010-05-13
 */
@Component
public class ReinsuranceCertificateValidator {

    public List<String> validate(ReinsuranceCertificateDto dto) {
        List<String> errors = new ArrayList<>();
        checkCertificateNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkLineCount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedTs(dto, errors);
        checkRatePct(dto, errors);
        checkPriority(dto, errors);
        checkVoyageRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPortOfDischarge(dto, errors);
        return errors;
    }

    private void checkCertificateNo(ReinsuranceCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceCertificateDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkLineCount(ReinsuranceCertificateDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkUpdatedTs(ReinsuranceCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured(ReinsuranceCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedTs(ReinsuranceCertificateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct(ReinsuranceCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPriority(ReinsuranceCertificateDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVoyageRef(ReinsuranceCertificateDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceCertificateDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge(ReinsuranceCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
