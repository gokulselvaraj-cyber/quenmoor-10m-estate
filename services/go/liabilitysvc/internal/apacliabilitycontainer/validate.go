// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitycontainer

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the apac liability container.
func Validate(r *ApacLiabilityContainer) error {
	if err := validateContainerNo(r); err != nil {
		return err
	}
	if err := validateLiabilityRef(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	return nil
}

func validateContainerNo(r *ApacLiabilityContainer) error {
	if strings.TrimSpace(r.ContainerNo) == "" {
		return fmt.Errorf("container no is required")
	}
	if len(r.ContainerNo) > 12 {
		return fmt.Errorf("container no exceeds 12 characters")
	}
	return nil
}

func validateLiabilityRef(r *ApacLiabilityContainer) error {
	if strings.TrimSpace(r.LiabilityRef) == "" {
		return fmt.Errorf("liability ref is required")
	}
	if len(r.LiabilityRef) > 10 {
		return fmt.Errorf("liability ref exceeds 10 characters")
	}
	return nil
}

func validateRatePct(r *ApacLiabilityContainer) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateQuantity(r *ApacLiabilityContainer) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *ApacLiabilityContainer) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateCountryCode(r *ApacLiabilityContainer) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validatePriority(r *ApacLiabilityContainer) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *ApacLiabilityContainer) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateDeductibleAmount(r *ApacLiabilityContainer) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfLoading(r *ApacLiabilityContainer) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateNetAmount(r *ApacLiabilityContainer) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *ApacLiabilityContainer) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(1999, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

