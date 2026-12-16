// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecommission

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea reinsurance commission.
func Validate(r *EmeaReinsuranceCommission) error {
	if err := validateCommissionNo(r); err != nil {
		return err
	}
	if err := validateReinsuranceRef(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	return nil
}

func validateCommissionNo(r *EmeaReinsuranceCommission) error {
	if strings.TrimSpace(r.CommissionNo) == "" {
		return fmt.Errorf("commission no is required")
	}
	if len(r.CommissionNo) > 12 {
		return fmt.Errorf("commission no exceeds 12 characters")
	}
	return nil
}

func validateReinsuranceRef(r *EmeaReinsuranceCommission) error {
	if strings.TrimSpace(r.ReinsuranceRef) == "" {
		return fmt.Errorf("reinsurance ref is required")
	}
	if len(r.ReinsuranceRef) > 10 {
		return fmt.Errorf("reinsurance ref exceeds 10 characters")
	}
	return nil
}

func validateTaxAmount(r *EmeaReinsuranceCommission) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *EmeaReinsuranceCommission) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateGrossWeightKg(r *EmeaReinsuranceCommission) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateQuantity(r *EmeaReinsuranceCommission) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSurveyorRef(r *EmeaReinsuranceCommission) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validatePortOfDischarge(r *EmeaReinsuranceCommission) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validatePriority(r *EmeaReinsuranceCommission) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSumInsured(r *EmeaReinsuranceCommission) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfLoading(r *EmeaReinsuranceCommission) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

