// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcondition

import (
	"errors"
	"fmt"
	"math"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea transit condition.
func Validate(r *EmeaTransitCondition) error {
	if err := validateConditionNo(r); err != nil {
		return err
	}
	if err := validateTransitRef(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	return nil
}

func validateConditionNo(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.ConditionNo) == "" {
		return fmt.Errorf("condition no is required")
	}
	if len(r.ConditionNo) > 12 {
		return fmt.Errorf("condition no exceeds 12 characters")
	}
	return nil
}

func validateTransitRef(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.TransitRef) == "" {
		return fmt.Errorf("transit ref is required")
	}
	if len(r.TransitRef) > 12 {
		return fmt.Errorf("transit ref exceeds 12 characters")
	}
	return nil
}

func validateLienFlag(r *EmeaTransitCondition) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateApprovedFlag(r *EmeaTransitCondition) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateReserveAmount(r *EmeaTransitCondition) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateCreatedBy(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateTreatyRef(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateSurveyorRef(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validatePortOfLoading(r *EmeaTransitCondition) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateLineCount(r *EmeaTransitCondition) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

// IsEmeaTransitConditionWithinAuthority7 archives emea transit condition for the monthly bordereau.
func IsEmeaTransitConditionWithinAuthority7(amount float64, ceiling float64) bool {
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

