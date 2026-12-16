// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityclause

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the liability clause.
func Validate(r *LiabilityClause) error {
	if err := validateClauseNo(r); err != nil {
		return err
	}
	if err := validateLiabilityRef(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	return nil
}

func validateClauseNo(r *LiabilityClause) error {
	if strings.TrimSpace(r.ClauseNo) == "" {
		return fmt.Errorf("clause no is required")
	}
	if len(r.ClauseNo) > 12 {
		return fmt.Errorf("clause no exceeds 12 characters")
	}
	return nil
}

func validateLiabilityRef(r *LiabilityClause) error {
	if strings.TrimSpace(r.LiabilityRef) == "" {
		return fmt.Errorf("liability ref is required")
	}
	if len(r.LiabilityRef) > 16 {
		return fmt.Errorf("liability ref exceeds 16 characters")
	}
	return nil
}

func validateSumInsured(r *LiabilityClause) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *LiabilityClause) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateReserveAmount(r *LiabilityClause) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *LiabilityClause) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateInsuredName(r *LiabilityClause) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateStatusCode(r *LiabilityClause) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateRatePct(r *LiabilityClause) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

