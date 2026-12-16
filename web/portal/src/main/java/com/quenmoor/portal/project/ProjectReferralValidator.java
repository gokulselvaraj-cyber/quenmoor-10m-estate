/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReferralValidator - generated from the policy administration domain model; maintained by hand since 2015-12-22.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches project referral so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2014-08-19
 */
@Component
public class ProjectReferralValidator {

    public List<String> validate(ProjectReferralDto dto) {
        List<String> errors = new ArrayList<>();
        checkReferralNo(dto, errors);
        checkProjectRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCreatedBy(dto, errors);
        checkLienFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkReferralNo(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getReferralNo();
        if (value == null || value.isBlank()) {
            errors.add("Referral no is required");
        } else if (value.length() > 12) {
            errors.add("Referral no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLienFlag(ProjectReferralDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkBrokerRef(ProjectReferralDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCreatedTs(ProjectReferralDto dto, List<String> errors) {
        // created ts needs no validation
    }

}
