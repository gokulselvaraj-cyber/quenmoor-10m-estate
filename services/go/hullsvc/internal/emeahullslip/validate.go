// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullslip

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea hull slip.
func Validate(r *EmeaHullSlip) error {
	if err := validateSlipNo(r); err != nil {
		return err
	}
	if err := validateHullRef(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	return nil
}

func validateSlipNo(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.SlipNo) == "" {
		return fmt.Errorf("slip no is required")
	}
	if len(r.SlipNo) > 12 {
		return fmt.Errorf("slip no exceeds 12 characters")
	}
	return nil
}

func validateHullRef(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.HullRef) == "" {
		return fmt.Errorf("hull ref is required")
	}
	if len(r.HullRef) > 16 {
		return fmt.Errorf("hull ref exceeds 16 characters")
	}
	return nil
}

func validateBrokerRef(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateInsuredName(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validatePerilCode(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validatePortOfLoading(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateContainerCount(r *EmeaHullSlip) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *EmeaHullSlip) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateRatePct(r *EmeaHullSlip) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateNetAmount(r *EmeaHullSlip) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *EmeaHullSlip) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

