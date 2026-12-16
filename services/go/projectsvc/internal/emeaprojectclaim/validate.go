// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectclaim

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea project claim.
func Validate(r *EmeaProjectClaim) error {
	if err := validateClaimNo(r); err != nil {
		return err
	}
	if err := validateProjectRef(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	return nil
}

func validateClaimNo(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.ClaimNo) == "" {
		return fmt.Errorf("claim no is required")
	}
	if len(r.ClaimNo) > 12 {
		return fmt.Errorf("claim no exceeds 12 characters")
	}
	return nil
}

func validateProjectRef(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.ProjectRef) == "" {
		return fmt.Errorf("project ref is required")
	}
	if len(r.ProjectRef) > 10 {
		return fmt.Errorf("project ref exceeds 10 characters")
	}
	return nil
}

func validateDeductibleAmount(r *EmeaProjectClaim) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateLineCount(r *EmeaProjectClaim) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateVesselName(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateCreatedBy(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateSettlementDate(r *EmeaProjectClaim) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(1998, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateInsuredName(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateClaimNo2(r *EmeaProjectClaim) error {
	if strings.TrimSpace(r.ClaimNo) == "" {
		return fmt.Errorf("claim no is required")
	}
	if len(r.ClaimNo) > 12 {
		return fmt.Errorf("claim no exceeds 12 characters")
	}
	return nil
}

