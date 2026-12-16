// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineexclusion

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the marine exclusion.
func Validate(r *MarineExclusion) error {
	if err := validateExclusionNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	return nil
}

func validateExclusionNo(r *MarineExclusion) error {
	if strings.TrimSpace(r.ExclusionNo) == "" {
		return fmt.Errorf("exclusion no is required")
	}
	if len(r.ExclusionNo) > 12 {
		return fmt.Errorf("exclusion no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *MarineExclusion) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 10 {
		return fmt.Errorf("marine ref exceeds 10 characters")
	}
	return nil
}

func validateDeductibleAmount(r *MarineExclusion) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossAmount(r *MarineExclusion) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSurveyorRef(r *MarineExclusion) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateCurrencyCode(r *MarineExclusion) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateCreatedBy(r *MarineExclusion) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateLienFlag(r *MarineExclusion) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateEffectiveDate(r *MarineExclusion) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2009, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCreatedTs(r *MarineExclusion) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1991, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateGrossWeightKg(r *MarineExclusion) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateVesselName(r *MarineExclusion) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateSumInsured(r *MarineExclusion) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 5000000 {
		return ErrOverLimit
	}
	return nil
}

