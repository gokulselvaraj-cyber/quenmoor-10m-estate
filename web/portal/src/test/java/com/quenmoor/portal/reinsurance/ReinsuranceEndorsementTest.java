/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceEndorsementTest - generated from the policy administration domain model; maintained by hand since 2015-06-05.
 */
package com.quenmoor.portal.reinsurance;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that allocates reinsurance endorsement for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2024-03-15
 */
public class ReinsuranceEndorsementTest {

    private ReinsuranceEndorsementValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsuranceEndorsementValidator();
    }

    @Test
    void rejectsMissingEndorsementNo() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for endorsement no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingStatusCode() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingLienFlag() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingCargoClass() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingRemarks() {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    /**
     * Reinsurance endorsement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite2(int endorsementNo) {
        final int limit = 1000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority2(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance2(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite3(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority3(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance3(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite4(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority4(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance4(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinCapacity(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority5(int endorsementNo) {
        final int limit = 1000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance5(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

}
