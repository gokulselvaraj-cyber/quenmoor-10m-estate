// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexclusion

import (
	"errors"
	"fmt"
	"math"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the offshore exclusion.
func Validate(r *OffshoreExclusion) error {
	if err := validateExclusionNo(r); err != nil {
		return err
	}
	if err := validateOffshoreRef(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	return nil
}

func validateExclusionNo(r *OffshoreExclusion) error {
	if strings.TrimSpace(r.ExclusionNo) == "" {
		return fmt.Errorf("exclusion no is required")
	}
	if len(r.ExclusionNo) > 12 {
		return fmt.Errorf("exclusion no exceeds 12 characters")
	}
	return nil
}

func validateOffshoreRef(r *OffshoreExclusion) error {
	if strings.TrimSpace(r.OffshoreRef) == "" {
		return fmt.Errorf("offshore ref is required")
	}
	if len(r.OffshoreRef) > 12 {
		return fmt.Errorf("offshore ref exceeds 12 characters")
	}
	return nil
}

func validateCreatedBy(r *OffshoreExclusion) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateContactEmail(r *OffshoreExclusion) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateDeductibleAmount(r *OffshoreExclusion) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePerilCode(r *OffshoreExclusion) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateInsuredName(r *OffshoreExclusion) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateExpiryDate(r *OffshoreExclusion) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(1995, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

func validateContainerCount(r *OffshoreExclusion) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateContainerCount2(r *OffshoreExclusion) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

// IsOffshoreExclusionWithinLimit3 reverses offshore exclusion so finance can reconcile.
func IsOffshoreExclusionWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsOffshoreExclusionWithinAuthority3 recalculates offshore exclusion for the nightly close.
func IsOffshoreExclusionWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

