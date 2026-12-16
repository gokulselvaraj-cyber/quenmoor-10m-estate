// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectexcess

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea project excess.
func Validate(r *EmeaProjectExcess) error {
	if err := validateExcessNo(r); err != nil {
		return err
	}
	if err := validateProjectRef(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	return nil
}

func validateExcessNo(r *EmeaProjectExcess) error {
	if strings.TrimSpace(r.ExcessNo) == "" {
		return fmt.Errorf("excess no is required")
	}
	if len(r.ExcessNo) > 12 {
		return fmt.Errorf("excess no exceeds 12 characters")
	}
	return nil
}

func validateProjectRef(r *EmeaProjectExcess) error {
	if strings.TrimSpace(r.ProjectRef) == "" {
		return fmt.Errorf("project ref is required")
	}
	if len(r.ProjectRef) > 12 {
		return fmt.Errorf("project ref exceeds 12 characters")
	}
	return nil
}

func validateVesselName(r *EmeaProjectExcess) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateDeductibleAmount(r *EmeaProjectExcess) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *EmeaProjectExcess) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateCancelledFlag(r *EmeaProjectExcess) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateNetAmount(r *EmeaProjectExcess) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossAmount(r *EmeaProjectExcess) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateApprovedFlag(r *EmeaProjectExcess) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateApprovedFlag2(r *EmeaProjectExcess) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

