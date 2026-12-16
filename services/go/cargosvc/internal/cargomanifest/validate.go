// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargomanifest

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the cargo manifest.
func Validate(r *CargoManifest) error {
	if err := validateManifestNo(r); err != nil {
		return err
	}
	if err := validateCargoRef(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	return nil
}

func validateManifestNo(r *CargoManifest) error {
	if strings.TrimSpace(r.ManifestNo) == "" {
		return fmt.Errorf("manifest no is required")
	}
	if len(r.ManifestNo) > 12 {
		return fmt.Errorf("manifest no exceeds 12 characters")
	}
	return nil
}

func validateCargoRef(r *CargoManifest) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 12 {
		return fmt.Errorf("cargo ref exceeds 12 characters")
	}
	return nil
}

func validateContainerCount(r *CargoManifest) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCountryCode(r *CargoManifest) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateQuantity(r *CargoManifest) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossAmount(r *CargoManifest) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedBy(r *CargoManifest) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateEffectiveDate(r *CargoManifest) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2012, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCurrencyCode(r *CargoManifest) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateGrossWeightKg(r *CargoManifest) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateRatePct(r *CargoManifest) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *CargoManifest) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateLineCount(r *CargoManifest) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

