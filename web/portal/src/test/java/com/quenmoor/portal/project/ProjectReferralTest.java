/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReferralTest - generated from the policy administration domain model; maintained by hand since 2005-04-23.
 */
package com.quenmoor.portal.project;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reverses project referral for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1998-04-18
 */
public class ProjectReferralTest {

    private ProjectReferralValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectReferralValidator();
    }

    @Test
    void rejectsMissingReferralNo() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for referral no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingTreatyRef() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingCreatedBy() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingLienFlag() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingBrokerRef() {
        ProjectReferralDto dto = new ProjectReferralDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    /**
     * Project referral flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinCapacity(int referralNo) {
        final int limit = 50;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

}
