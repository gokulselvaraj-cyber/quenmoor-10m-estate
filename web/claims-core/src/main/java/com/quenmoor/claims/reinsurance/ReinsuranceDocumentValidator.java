/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDocumentValidator - generated from the policy administration domain model; maintained by hand since 1997-08-10.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates reinsurance document for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1996-01-24
 */
@Component
public class ReinsuranceDocumentValidator {

    public List<String> validate(ReinsuranceDocumentDto dto) {
        List<String> errors = new ArrayList<>();
        checkDocumentNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkContactEmail(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkStatusCode(dto, errors);
        checkPerilCode(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkDocumentNo(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkReserveAmount(ReinsuranceDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTreatyRef(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkDeductibleAmount(ReinsuranceDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfDischarge(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkContactEmail(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkGrossWeightKg(ReinsuranceDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkStatusCode(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPerilCode(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkExpiryDate(ReinsuranceDocumentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkDocumentNo2(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(ReinsuranceDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount3(ReinsuranceDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPerilCode2(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkDocumentNo3(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkBrokerRef2(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkPortOfDischarge3(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkStatusCode2(ReinsuranceDocumentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
