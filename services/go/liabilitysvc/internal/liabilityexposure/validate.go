// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexposure

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the liability exposure.
func Validate(r *LiabilityExposure) error {
	if err := validateExposureNo(r); err != nil {
		return err
	}
	if err := validateLiabilityRef(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	return nil
}

func validateExposureNo(r *LiabilityExposure) error {
	if strings.TrimSpace(r.ExposureNo) == "" {
		return fmt.Errorf("exposure no is required")
	}
	if len(r.ExposureNo) > 12 {
		return fmt.Errorf("exposure no exceeds 12 characters")
	}
	return nil
}

func validateLiabilityRef(r *LiabilityExposure) error {
	if strings.TrimSpace(r.LiabilityRef) == "" {
		return fmt.Errorf("liability ref is required")
	}
	if len(r.LiabilityRef) > 12 {
		return fmt.Errorf("liability ref exceeds 12 characters")
	}
	return nil
}

func validateQuantity(r *LiabilityExposure) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSumInsured(r *LiabilityExposure) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *LiabilityExposure) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validatePerilCode(r *LiabilityExposure) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateContainerCount(r *LiabilityExposure) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *LiabilityExposure) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2012, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validatePortOfDischarge(r *LiabilityExposure) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateTreatyRef(r *LiabilityExposure) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateGrossAmount(r *LiabilityExposure) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCountryCode(r *LiabilityExposure) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

