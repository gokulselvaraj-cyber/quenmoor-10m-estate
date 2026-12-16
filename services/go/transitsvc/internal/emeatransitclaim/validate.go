// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitclaim

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea transit claim.
func Validate(r *EmeaTransitClaim) error {
	if err := validateClaimNo(r); err != nil {
		return err
	}
	if err := validateTransitRef(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	return nil
}

func validateClaimNo(r *EmeaTransitClaim) error {
	if strings.TrimSpace(r.ClaimNo) == "" {
		return fmt.Errorf("claim no is required")
	}
	if len(r.ClaimNo) > 12 {
		return fmt.Errorf("claim no exceeds 12 characters")
	}
	return nil
}

func validateTransitRef(r *EmeaTransitClaim) error {
	if strings.TrimSpace(r.TransitRef) == "" {
		return fmt.Errorf("transit ref is required")
	}
	if len(r.TransitRef) > 10 {
		return fmt.Errorf("transit ref exceeds 10 characters")
	}
	return nil
}

func validateEffectiveDate(r *EmeaTransitClaim) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(1994, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateTreatyRef(r *EmeaTransitClaim) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateSumInsured(r *EmeaTransitClaim) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateTaxAmount(r *EmeaTransitClaim) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *EmeaTransitClaim) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateGrossWeightKg(r *EmeaTransitClaim) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossAmount(r *EmeaTransitClaim) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *EmeaTransitClaim) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2009, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

