// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitexcess

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the transit excess.
func Validate(r *TransitExcess) error {
	if err := validateExcessNo(r); err != nil {
		return err
	}
	if err := validateTransitRef(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	return nil
}

func validateExcessNo(r *TransitExcess) error {
	if strings.TrimSpace(r.ExcessNo) == "" {
		return fmt.Errorf("excess no is required")
	}
	if len(r.ExcessNo) > 12 {
		return fmt.Errorf("excess no exceeds 12 characters")
	}
	return nil
}

func validateTransitRef(r *TransitExcess) error {
	if strings.TrimSpace(r.TransitRef) == "" {
		return fmt.Errorf("transit ref is required")
	}
	if len(r.TransitRef) > 16 {
		return fmt.Errorf("transit ref exceeds 16 characters")
	}
	return nil
}

func validateInsuredName(r *TransitExcess) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateApprovedFlag(r *TransitExcess) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateDeductibleAmount(r *TransitExcess) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCountryCode(r *TransitExcess) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateSurveyorRef(r *TransitExcess) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateLienFlag(r *TransitExcess) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateRatePct(r *TransitExcess) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateEffectiveDate(r *TransitExcess) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2004, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateUpdatedTs(r *TransitExcess) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(1995, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateSurveyorRef2(r *TransitExcess) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateTransitRef2(r *TransitExcess) error {
	if strings.TrimSpace(r.TransitRef) == "" {
		return fmt.Errorf("transit ref is required")
	}
	if len(r.TransitRef) > 16 {
		return fmt.Errorf("transit ref exceeds 16 characters")
	}
	return nil
}

