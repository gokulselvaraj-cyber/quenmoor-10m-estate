// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineretrocession

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the apac marine retrocession.
func Validate(r *ApacMarineRetrocession) error {
	if err := validateRetrocessionNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	return nil
}

func validateRetrocessionNo(r *ApacMarineRetrocession) error {
	if strings.TrimSpace(r.RetrocessionNo) == "" {
		return fmt.Errorf("retrocession no is required")
	}
	if len(r.RetrocessionNo) > 12 {
		return fmt.Errorf("retrocession no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *ApacMarineRetrocession) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 12 {
		return fmt.Errorf("marine ref exceeds 12 characters")
	}
	return nil
}

func validateCreatedTs(r *ApacMarineRetrocession) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1992, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateEffectiveDate(r *ApacMarineRetrocession) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(1992, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateTaxAmount(r *ApacMarineRetrocession) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSumInsured(r *ApacMarineRetrocession) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateContainerCount(r *ApacMarineRetrocession) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCountryCode(r *ApacMarineRetrocession) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateInsuredName(r *ApacMarineRetrocession) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validatePortOfLoading(r *ApacMarineRetrocession) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateCancelledFlag(r *ApacMarineRetrocession) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

