// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragewarranty

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea storage warranty.
func Validate(r *EmeaStorageWarranty) error {
	if err := validateWarrantyNo(r); err != nil {
		return err
	}
	if err := validateStorageRef(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	return nil
}

func validateWarrantyNo(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.WarrantyNo) == "" {
		return fmt.Errorf("warranty no is required")
	}
	if len(r.WarrantyNo) > 12 {
		return fmt.Errorf("warranty no exceeds 12 characters")
	}
	return nil
}

func validateStorageRef(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.StorageRef) == "" {
		return fmt.Errorf("storage ref is required")
	}
	if len(r.StorageRef) > 16 {
		return fmt.Errorf("storage ref exceeds 16 characters")
	}
	return nil
}

func validateCountryCode(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateCurrencyCode(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateCreatedBy(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateInsuredName(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateSumInsured(r *EmeaStorageWarranty) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossWeightKg(r *EmeaStorageWarranty) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLineCount(r *EmeaStorageWarranty) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossAmount(r *EmeaStorageWarranty) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validatePortOfDischarge(r *EmeaStorageWarranty) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateQuantity(r *EmeaStorageWarranty) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateApprovedFlag(r *EmeaStorageWarranty) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

