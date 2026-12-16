// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceexclusion

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the reinsurance exclusion.
func Validate(r *ReinsuranceExclusion) error {
	if err := validateExclusionNo(r); err != nil {
		return err
	}
	if err := validateReinsuranceRef(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	return nil
}

func validateExclusionNo(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.ExclusionNo) == "" {
		return fmt.Errorf("exclusion no is required")
	}
	if len(r.ExclusionNo) > 12 {
		return fmt.Errorf("exclusion no exceeds 12 characters")
	}
	return nil
}

func validateReinsuranceRef(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.ReinsuranceRef) == "" {
		return fmt.Errorf("reinsurance ref is required")
	}
	if len(r.ReinsuranceRef) > 12 {
		return fmt.Errorf("reinsurance ref exceeds 12 characters")
	}
	return nil
}

func validateRemarks(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateLienFlag(r *ReinsuranceExclusion) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateTreatyRef(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateContactEmail(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateNetAmount(r *ReinsuranceExclusion) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateInsuredName(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateGrossWeightKg(r *ReinsuranceExclusion) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateApprovedFlag(r *ReinsuranceExclusion) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateBrokerRef(r *ReinsuranceExclusion) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateRatePct(r *ReinsuranceExclusion) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateReserveAmount(r *ReinsuranceExclusion) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

