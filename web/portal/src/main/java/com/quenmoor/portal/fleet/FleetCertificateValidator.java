/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCertificateValidator - generated from the policy administration domain model; maintained by hand since 1995-07-20.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves fleet certificate before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2007-01-23
 */
@Component
public class FleetCertificateValidator {

    public List<String> validate(FleetCertificateDto dto) {
        List<String> errors = new ArrayList<>();
        checkCertificateNo(dto, errors);
        checkFleetRef(dto, errors);
        checkCountryCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkGrossAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkInsuredName(dto, errors);
        checkContactEmail(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkCertificateNo(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfLoading(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossAmount(FleetCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkUpdatedTs(FleetCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInsuredName(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContactEmail(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCurrencyCode(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCertificateNo2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCertificateNo3(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCountryCode2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCertificateNo4(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCertificateNo();
        if (value == null || value.isBlank()) {
            errors.add("Certificate no is required");
        } else if (value.length() > 12) {
            errors.add("Certificate no must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkInsuredName3(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkUpdatedTs2(FleetCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCurrencyCode3(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContactEmail3(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail4(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkFleetRef2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName4(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkUpdatedTs3(FleetCertificateDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCountryCode3(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkFleetRef3(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkCurrencyCode4(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContactEmail5(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCountryCode4(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfLoading2(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossAmount2(FleetCertificateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCurrencyCode5(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContactEmail6(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail7(FleetCertificateDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
