// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreserve

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea inland reserve.
func Validate(r *EmeaInlandReserve) error {
	if err := validateReserveNo(r); err != nil {
		return err
	}
	if err := validateInlandRef(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	return nil
}

func validateReserveNo(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.ReserveNo) == "" {
		return fmt.Errorf("reserve no is required")
	}
	if len(r.ReserveNo) > 12 {
		return fmt.Errorf("reserve no exceeds 12 characters")
	}
	return nil
}

func validateInlandRef(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.InlandRef) == "" {
		return fmt.Errorf("inland ref is required")
	}
	if len(r.InlandRef) > 10 {
		return fmt.Errorf("inland ref exceeds 10 characters")
	}
	return nil
}

func validateReserveAmount(r *EmeaInlandReserve) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateTaxAmount(r *EmeaInlandReserve) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateSettlementDate(r *EmeaInlandReserve) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2001, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateVoyageRef(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validatePerilCode(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateRatePct(r *EmeaInlandReserve) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateRemarks(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateContactEmail(r *EmeaInlandReserve) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

