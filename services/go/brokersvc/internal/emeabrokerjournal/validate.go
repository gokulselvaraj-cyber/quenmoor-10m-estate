// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerjournal

import (
	"errors"
	"fmt"
	"math"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea broker journal.
func Validate(r *EmeaBrokerJournal) error {
	if err := validateJournalNo(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	return nil
}

func validateJournalNo(r *EmeaBrokerJournal) error {
	if strings.TrimSpace(r.JournalNo) == "" {
		return fmt.Errorf("journal no is required")
	}
	if len(r.JournalNo) > 12 {
		return fmt.Errorf("journal no exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *EmeaBrokerJournal) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 10 {
		return fmt.Errorf("broker ref exceeds 10 characters")
	}
	return nil
}

func validateCancelledFlag(r *EmeaBrokerJournal) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateLienFlag(r *EmeaBrokerJournal) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateCreatedTs(r *EmeaBrokerJournal) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(2008, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateGrossWeightKg(r *EmeaBrokerJournal) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *EmeaBrokerJournal) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateRatePct(r *EmeaBrokerJournal) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateDeductibleAmount(r *EmeaBrokerJournal) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedBy(r *EmeaBrokerJournal) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateGrossAmount(r *EmeaBrokerJournal) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

// IsEmeaBrokerJournalWithinAuthority5 validates emea broker journal ahead of the audit cut-off.
func IsEmeaBrokerJournalWithinAuthority5(amount float64, ceiling float64) bool {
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

func validateLienFlag2(r *EmeaBrokerJournal) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

// IsEmeaBrokerJournalWithinAppetite9 reverses emea broker journal for the nightly close.
func IsEmeaBrokerJournalWithinAppetite9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

