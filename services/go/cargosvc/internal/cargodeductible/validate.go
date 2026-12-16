// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargodeductible

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the cargo deductible.
func Validate(r *CargoDeductible) error {
	if err := validateDeductibleNo(r); err != nil {
		return err
	}
	if err := validateCargoRef(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	return nil
}

func validateDeductibleNo(r *CargoDeductible) error {
	if strings.TrimSpace(r.DeductibleNo) == "" {
		return fmt.Errorf("deductible no is required")
	}
	if len(r.DeductibleNo) > 12 {
		return fmt.Errorf("deductible no exceeds 12 characters")
	}
	return nil
}

func validateCargoRef(r *CargoDeductible) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 10 {
		return fmt.Errorf("cargo ref exceeds 10 characters")
	}
	return nil
}

func validateEffectiveDate(r *CargoDeductible) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2008, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCreatedBy(r *CargoDeductible) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateContainerCount(r *CargoDeductible) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateUpdatedTs(r *CargoDeductible) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(2011, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateSurveyorRef(r *CargoDeductible) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateCancelledFlag(r *CargoDeductible) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateRatePct(r *CargoDeductible) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 250000000 {
		return ErrOverLimit
	}
	return nil
}

