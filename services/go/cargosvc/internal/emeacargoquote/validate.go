// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoquote

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea cargo quote.
func Validate(r *EmeaCargoQuote) error {
	if err := validateQuoteNo(r); err != nil {
		return err
	}
	if err := validateCargoRef(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	return nil
}

func validateQuoteNo(r *EmeaCargoQuote) error {
	if strings.TrimSpace(r.QuoteNo) == "" {
		return fmt.Errorf("quote no is required")
	}
	if len(r.QuoteNo) > 12 {
		return fmt.Errorf("quote no exceeds 12 characters")
	}
	return nil
}

func validateCargoRef(r *EmeaCargoQuote) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 16 {
		return fmt.Errorf("cargo ref exceeds 16 characters")
	}
	return nil
}

func validateVoyageRef(r *EmeaCargoQuote) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateRatePct(r *EmeaCargoQuote) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateExpiryDate(r *EmeaCargoQuote) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(1999, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

func validateLineCount(r *EmeaCargoQuote) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateVesselName(r *EmeaCargoQuote) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateGrossAmount(r *EmeaCargoQuote) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateApprovedFlag(r *EmeaCargoQuote) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateLienFlag(r *EmeaCargoQuote) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateEffectiveDate(r *EmeaCargoQuote) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2003, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateReserveAmount(r *EmeaCargoQuote) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

