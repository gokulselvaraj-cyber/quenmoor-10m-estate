// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulldocument

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the hull document.
func Validate(r *HullDocument) error {
	if err := validateDocumentNo(r); err != nil {
		return err
	}
	if err := validateHullRef(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	return nil
}

func validateDocumentNo(r *HullDocument) error {
	if strings.TrimSpace(r.DocumentNo) == "" {
		return fmt.Errorf("document no is required")
	}
	if len(r.DocumentNo) > 12 {
		return fmt.Errorf("document no exceeds 12 characters")
	}
	return nil
}

func validateHullRef(r *HullDocument) error {
	if strings.TrimSpace(r.HullRef) == "" {
		return fmt.Errorf("hull ref is required")
	}
	if len(r.HullRef) > 12 {
		return fmt.Errorf("hull ref exceeds 12 characters")
	}
	return nil
}

func validateRatePct(r *HullDocument) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSumInsured(r *HullDocument) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePriority(r *HullDocument) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *HullDocument) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2008, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateDeductibleAmount(r *HullDocument) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateExpiryDate(r *HullDocument) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(2010, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

func validateVesselName(r *HullDocument) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateBrokerRef(r *HullDocument) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateGrossAmount(r *HullDocument) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *HullDocument) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

