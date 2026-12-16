// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecommission

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the marine commission.
func Validate(r *MarineCommission) error {
	if err := validateCommissionNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	return nil
}

func validateCommissionNo(r *MarineCommission) error {
	if strings.TrimSpace(r.CommissionNo) == "" {
		return fmt.Errorf("commission no is required")
	}
	if len(r.CommissionNo) > 12 {
		return fmt.Errorf("commission no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *MarineCommission) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 10 {
		return fmt.Errorf("marine ref exceeds 10 characters")
	}
	return nil
}

func validatePortOfDischarge(r *MarineCommission) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateStatusCode(r *MarineCommission) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateNetAmount(r *MarineCommission) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateRemarks(r *MarineCommission) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateLienFlag(r *MarineCommission) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateContactEmail(r *MarineCommission) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateCountryCode(r *MarineCommission) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateSumInsured(r *MarineCommission) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 250000000 {
		return ErrOverLimit
	}
	return nil
}

