// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectlimit

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the project limit.
func Validate(r *ProjectLimit) error {
	if err := validateLimitNo(r); err != nil {
		return err
	}
	if err := validateProjectRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	return nil
}

func validateLimitNo(r *ProjectLimit) error {
	if strings.TrimSpace(r.LimitNo) == "" {
		return fmt.Errorf("limit no is required")
	}
	if len(r.LimitNo) > 12 {
		return fmt.Errorf("limit no exceeds 12 characters")
	}
	return nil
}

func validateProjectRef(r *ProjectLimit) error {
	if strings.TrimSpace(r.ProjectRef) == "" {
		return fmt.Errorf("project ref is required")
	}
	if len(r.ProjectRef) > 12 {
		return fmt.Errorf("project ref exceeds 12 characters")
	}
	return nil
}

func validateLineCount(r *ProjectLimit) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePriority(r *ProjectLimit) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCancelledFlag(r *ProjectLimit) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateSurveyorRef(r *ProjectLimit) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateVoyageRef(r *ProjectLimit) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateNetAmount(r *ProjectLimit) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *ProjectLimit) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateReserveAmount(r *ProjectLimit) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

