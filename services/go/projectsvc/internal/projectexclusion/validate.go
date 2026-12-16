// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectexclusion

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the project exclusion.
func Validate(r *ProjectExclusion) error {
	if err := validateExclusionNo(r); err != nil {
		return err
	}
	if err := validateProjectRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	return nil
}

func validateExclusionNo(r *ProjectExclusion) error {
	if strings.TrimSpace(r.ExclusionNo) == "" {
		return fmt.Errorf("exclusion no is required")
	}
	if len(r.ExclusionNo) > 12 {
		return fmt.Errorf("exclusion no exceeds 12 characters")
	}
	return nil
}

func validateProjectRef(r *ProjectExclusion) error {
	if strings.TrimSpace(r.ProjectRef) == "" {
		return fmt.Errorf("project ref is required")
	}
	if len(r.ProjectRef) > 12 {
		return fmt.Errorf("project ref exceeds 12 characters")
	}
	return nil
}

func validateLineCount(r *ProjectExclusion) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *ProjectExclusion) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validatePortOfDischarge(r *ProjectExclusion) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateEffectiveDate(r *ProjectExclusion) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2010, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateVesselName(r *ProjectExclusion) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateTaxAmount(r *ProjectExclusion) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePerilCode(r *ProjectExclusion) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateCancelledFlag(r *ProjectExclusion) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

