// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycurrency

import (
	"errors"
	"fmt"
	"math"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the liability currency.
func Validate(r *LiabilityCurrency) error {
	if err := validateCurrencyNo(r); err != nil {
		return err
	}
	if err := validateLiabilityRef(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	return nil
}

func validateCurrencyNo(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.CurrencyNo) == "" {
		return fmt.Errorf("currency no is required")
	}
	if len(r.CurrencyNo) > 12 {
		return fmt.Errorf("currency no exceeds 12 characters")
	}
	return nil
}

func validateLiabilityRef(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.LiabilityRef) == "" {
		return fmt.Errorf("liability ref is required")
	}
	if len(r.LiabilityRef) > 10 {
		return fmt.Errorf("liability ref exceeds 10 characters")
	}
	return nil
}

func validateGrossAmount(r *LiabilityCurrency) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedBy(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateStatusCode(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateCurrencyCode(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateInsuredName(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateContactEmail(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validatePortOfDischarge(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateCargoClass(r *LiabilityCurrency) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

// IsLiabilityCurrencyWithinTolerance4 loads liability currency when the vessel changes flag.
func IsLiabilityCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

