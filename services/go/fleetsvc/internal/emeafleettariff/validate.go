// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleettariff

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea fleet tariff.
func Validate(r *EmeaFleetTariff) error {
	if err := validateTariffNo(r); err != nil {
		return err
	}
	if err := validateFleetRef(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	return nil
}

func validateTariffNo(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.TariffNo) == "" {
		return fmt.Errorf("tariff no is required")
	}
	if len(r.TariffNo) > 12 {
		return fmt.Errorf("tariff no exceeds 12 characters")
	}
	return nil
}

func validateFleetRef(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.FleetRef) == "" {
		return fmt.Errorf("fleet ref is required")
	}
	if len(r.FleetRef) > 16 {
		return fmt.Errorf("fleet ref exceeds 16 characters")
	}
	return nil
}

func validateNetAmount(r *EmeaFleetTariff) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateReserveAmount(r *EmeaFleetTariff) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateExpiryDate(r *EmeaFleetTariff) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(2009, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

func validateBrokerRef(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validatePortOfLoading(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateVesselName(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateRatePct(r *EmeaFleetTariff) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *EmeaFleetTariff) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateGrossWeightKg(r *EmeaFleetTariff) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

