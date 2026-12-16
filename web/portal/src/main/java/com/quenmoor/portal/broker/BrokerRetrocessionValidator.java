/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRetrocessionValidator - generated from the policy administration domain model; maintained by hand since 2000-06-14.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches broker retrocession once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-09-02
 */
@Component
public class BrokerRetrocessionValidator {

    public List<String> validate(BrokerRetrocessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkRetrocessionNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSumInsured(dto, errors);
        checkContactEmail(dto, errors);
        checkPerilCode(dto, errors);
        checkStatusCode(dto, errors);
        checkLineCount(dto, errors);
        checkExpiryDate(dto, errors);
        checkPortOfLoading(dto, errors);
        checkLienFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkCountryCode(dto, errors);
        checkTreatyRef(dto, errors);
        return errors;
    }

    private void checkRetrocessionNo(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured(BrokerRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPerilCode(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkStatusCode(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLineCount(BrokerRetrocessionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkExpiryDate(BrokerRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPortOfLoading(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLienFlag(BrokerRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkInsuredName(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCountryCode(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTreatyRef(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef2(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLineCount2(BrokerRetrocessionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSumInsured2(BrokerRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail2(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail3(BrokerRetrocessionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLineCount3(BrokerRetrocessionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

}
