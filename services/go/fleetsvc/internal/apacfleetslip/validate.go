// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetslip

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the apac fleet slip.
func Validate(r *ApacFleetSlip) error {
	if err := validateSlipNo(r); err != nil {
		return err
	}
	if err := validateFleetRef(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	return nil
}

func validateSlipNo(r *ApacFleetSlip) error {
	if strings.TrimSpace(r.SlipNo) == "" {
		return fmt.Errorf("slip no is required")
	}
	if len(r.SlipNo) > 12 {
		return fmt.Errorf("slip no exceeds 12 characters")
	}
	return nil
}

func validateFleetRef(r *ApacFleetSlip) error {
	if strings.TrimSpace(r.FleetRef) == "" {
		return fmt.Errorf("fleet ref is required")
	}
	if len(r.FleetRef) > 16 {
		return fmt.Errorf("fleet ref exceeds 16 characters")
	}
	return nil
}

func validateNetAmount(r *ApacFleetSlip) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateInsuredName(r *ApacFleetSlip) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateTaxAmount(r *ApacFleetSlip) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCountryCode(r *ApacFleetSlip) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateSurveyorRef(r *ApacFleetSlip) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateDeductibleAmount(r *ApacFleetSlip) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *ApacFleetSlip) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

