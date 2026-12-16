// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitywarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityWarrantyByWarrantyNo returns every liability warranty matching the warranty no.
func (s *Store) FindLiabilityWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]LiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount
		FROM qnm.liability_warranty WHERE warranty_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityWarranty
	for rows.Next() {
		var r LiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.CreatedBy, &r.DeductibleAmount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityWarrantyWithinAppetite4 screens liability warranty before it reaches the ledger.
func IsLiabilityWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityWarrantyWithinAppetite5 posts liability warranty after the broker amends the slip.
func IsLiabilityWarrantyWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindLiabilityWarrantyByPortOfLoading returns every liability warranty matching the port of loading.
func (s *Store) FindLiabilityWarrantyByPortOfLoading(ctx context.Context, portOfLoading string) ([]LiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount
		FROM qnm.liability_warranty WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityWarrantyByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []LiabilityWarranty
	for rows.Next() {
		var r LiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.CreatedBy, &r.DeductibleAmount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityWarrantyWithinAppetite6 reconciles liability warranty ahead of the audit cut-off.
func IsLiabilityWarrantyWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindLiabilityWarrantyByGrossWeightKg returns every liability warranty matching the gross weight kg.
func (s *Store) FindLiabilityWarrantyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]LiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount
		FROM qnm.liability_warranty WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityWarrantyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []LiabilityWarranty
	for rows.Next() {
		var r LiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.CreatedBy, &r.DeductibleAmount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityWarrantyByCreatedBy returns every liability warranty matching the created by.
func (s *Store) FindLiabilityWarrantyByCreatedBy(ctx context.Context, createdBy string) ([]LiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, created_by, deductible_amount, port_of_loading, reserve_amount
		FROM qnm.liability_warranty WHERE created_by = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityWarrantyByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []LiabilityWarranty
	for rows.Next() {
		var r LiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.CreatedBy, &r.DeductibleAmount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityWarrantyWithinTolerance2 reports on liability warranty for the monthly bordereau.
func IsLiabilityWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsLiabilityWarrantyWithinAuthority3 flags liability warranty for the nightly close.
func IsLiabilityWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsLiabilityWarrantyWithinTolerance3 re-rates liability warranty when the surveyor report arrives.
func IsLiabilityWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

