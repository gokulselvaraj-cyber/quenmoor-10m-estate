// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandlineslip

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the inland lineslip.
func Validate(r *InlandLineslip) error {
	if err := validateLineslipNo(r); err != nil {
		return err
	}
	if err := validateInlandRef(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	return nil
}

func validateLineslipNo(r *InlandLineslip) error {
	if strings.TrimSpace(r.LineslipNo) == "" {
		return fmt.Errorf("lineslip no is required")
	}
	if len(r.LineslipNo) > 12 {
		return fmt.Errorf("lineslip no exceeds 12 characters")
	}
	return nil
}

func validateInlandRef(r *InlandLineslip) error {
	if strings.TrimSpace(r.InlandRef) == "" {
		return fmt.Errorf("inland ref is required")
	}
	if len(r.InlandRef) > 12 {
		return fmt.Errorf("inland ref exceeds 12 characters")
	}
	return nil
}

func validateApprovedFlag(r *InlandLineslip) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validatePriority(r *InlandLineslip) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateBrokerRef(r *InlandLineslip) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateStatusCode(r *InlandLineslip) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateCancelledFlag(r *InlandLineslip) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateLineCount(r *InlandLineslip) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateNetAmount(r *InlandLineslip) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

