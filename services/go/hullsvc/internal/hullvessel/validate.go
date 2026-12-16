// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullvessel

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the hull vessel.
func Validate(r *HullVessel) error {
	if err := validateVesselNo(r); err != nil {
		return err
	}
	if err := validateHullRef(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	return nil
}

func validateVesselNo(r *HullVessel) error {
	if strings.TrimSpace(r.VesselNo) == "" {
		return fmt.Errorf("vessel no is required")
	}
	if len(r.VesselNo) > 12 {
		return fmt.Errorf("vessel no exceeds 12 characters")
	}
	return nil
}

func validateHullRef(r *HullVessel) error {
	if strings.TrimSpace(r.HullRef) == "" {
		return fmt.Errorf("hull ref is required")
	}
	if len(r.HullRef) > 16 {
		return fmt.Errorf("hull ref exceeds 16 characters")
	}
	return nil
}

func validateRatePct(r *HullVessel) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossWeightKg(r *HullVessel) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedBy(r *HullVessel) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateCancelledFlag(r *HullVessel) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateContainerCount(r *HullVessel) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *HullVessel) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateBrokerRef(r *HullVessel) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateVoyageRef(r *HullVessel) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

