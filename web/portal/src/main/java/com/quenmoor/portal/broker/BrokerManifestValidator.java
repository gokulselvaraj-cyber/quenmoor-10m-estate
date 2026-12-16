/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerManifestValidator - generated from the policy administration domain model; maintained by hand since 2012-12-12.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates broker manifest for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1999-02-04
 */
@Component
public class BrokerManifestValidator {

    public List<String> validate(BrokerManifestDto dto) {
        List<String> errors = new ArrayList<>();
        checkManifestNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkVoyageRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkRatePct(dto, errors);
        checkContainerCount(dto, errors);
        checkPerilCode(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkManifestNo(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(BrokerManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVoyageRef(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag(BrokerManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkRatePct(BrokerManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkContainerCount(BrokerManifestDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLienFlag(BrokerManifestDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfLoading(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRatePct2(BrokerManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPortOfLoading2(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading3(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRatePct3(BrokerManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCancelledFlag2(BrokerManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading4(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount2(BrokerManifestDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCancelledFlag3(BrokerManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPerilCode2(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVoyageRef2(BrokerManifestDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
