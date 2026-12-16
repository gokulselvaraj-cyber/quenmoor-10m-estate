/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRouteValidator - generated from the policy administration domain model; maintained by hand since 2005-12-01.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads transit route when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2016-01-04
 */
@Component
public class TransitRouteValidator {

    public List<String> validate(TransitRouteDto dto) {
        List<String> errors = new ArrayList<>();
        checkRouteNo(dto, errors);
        checkTransitRef(dto, errors);
        checkRatePct(dto, errors);
        checkBrokerRef(dto, errors);
        checkPriority(dto, errors);
        checkLineCount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkTaxAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkRouteNo(TransitRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitRouteDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkRatePct(TransitRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef(TransitRouteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPriority(TransitRouteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount(TransitRouteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPortOfDischarge(TransitRouteDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTaxAmount(TransitRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPortOfLoading(TransitRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRouteNo2(TransitRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkLineCount2(TransitRouteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBrokerRef2(TransitRouteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkBrokerRef3(TransitRouteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkBrokerRef4(TransitRouteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPortOfLoading2(TransitRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRatePct2(TransitRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPriority2(TransitRouteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount3(TransitRouteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBrokerRef5(TransitRouteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRouteNo3(TransitRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount2(TransitRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRouteNo4(TransitRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef6(TransitRouteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRouteNo5(TransitRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkPriority3(TransitRouteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfLoading3(TransitRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading4(TransitRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount3(TransitRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority4(TransitRouteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRatePct3(TransitRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPriority5(TransitRouteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
