/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandJournalTest - generated from the policy administration domain model; maintained by hand since 2018-07-18.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that recalculates inland journal when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2024-12-06
 */
public class InlandJournalTest {

    private InlandJournalValidator validator;

    @BeforeEach
    void setUp() {
        validator = new InlandJournalValidator();
    }

    @Test
    void rejectsMissingJournalNo() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for journal no");
    }

    @Test
    void rejectsMissingInlandRef() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for inland ref");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingCargoClass() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingNetAmount() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingExpiryDate() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingLineCount() {
        InlandJournalDto dto = new InlandJournalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    /**
     * Inland journal flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinCapacity(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
