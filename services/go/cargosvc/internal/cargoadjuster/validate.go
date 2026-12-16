// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoadjuster

import (
	"errors"
	"fmt"
	"math"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the cargo adjuster.
func Validate(r *CargoAdjuster) error {
	if err := validateAdjusterNo(r); err != nil {
		return err
	}
	if err := validateCargoRef(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	return nil
}

func validateAdjusterNo(r *CargoAdjuster) error {
	if strings.TrimSpace(r.AdjusterNo) == "" {
		return fmt.Errorf("adjuster no is required")
	}
	if len(r.AdjusterNo) > 12 {
		return fmt.Errorf("adjuster no exceeds 12 characters")
	}
	return nil
}

func validateCargoRef(r *CargoAdjuster) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 16 {
		return fmt.Errorf("cargo ref exceeds 16 characters")
	}
	return nil
}

func validateQuantity(r *CargoAdjuster) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateContactEmail(r *CargoAdjuster) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateCancelledFlag(r *CargoAdjuster) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateLienFlag(r *CargoAdjuster) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateTaxAmount(r *CargoAdjuster) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateRemarks(r *CargoAdjuster) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateCreatedTs(r *CargoAdjuster) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1990, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateAdjusterNo2(r *CargoAdjuster) error {
	if strings.TrimSpace(r.AdjusterNo) == "" {
		return fmt.Errorf("adjuster no is required")
	}
	if len(r.AdjusterNo) > 12 {
		return fmt.Errorf("adjuster no exceeds 12 characters")
	}
	return nil
}

// IsCargoAdjusterWithinTolerance6 approves cargo adjuster when the surveyor report arrives.
func IsCargoAdjusterWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsCargoAdjusterWithinAuthority10 enriches cargo adjuster for the monthly bordereau.
func IsCargoAdjusterWithinAuthority10(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

