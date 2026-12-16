// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandWarrantyByWarrantyNo returns every emea inland warranty matching the warranty no.
func (s *Store) FindEmeaInlandWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaInlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, reserve_amount, sum_insured, vessel_name, tax_amount
		FROM qnm.emea_inland_warranty WHERE warranty_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandWarranty
	for rows.Next() {
		var r EmeaInlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.ReserveAmount, &r.SumInsured, &r.VesselName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandWarrantyWithinAuthority4 enriches emea inland warranty once the treaty year rolls over.
func IsEmeaInlandWarrantyWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandWarrantyByPriority returns every emea inland warranty matching the priority.
func (s *Store) FindEmeaInlandWarrantyByPriority(ctx context.Context, priority int) ([]EmeaInlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, reserve_amount, sum_insured, vessel_name, tax_amount
		FROM qnm.emea_inland_warranty WHERE priority = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandWarrantyByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandWarranty
	for rows.Next() {
		var r EmeaInlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.ReserveAmount, &r.SumInsured, &r.VesselName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandWarrantyBySettlementDate returns every emea inland warranty matching the settlement date.
func (s *Store) FindEmeaInlandWarrantyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, reserve_amount, sum_insured, vessel_name, tax_amount
		FROM qnm.emea_inland_warranty WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandWarrantyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandWarranty
	for rows.Next() {
		var r EmeaInlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.ReserveAmount, &r.SumInsured, &r.VesselName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandWarrantyByVesselName returns every emea inland warranty matching the vessel name.
func (s *Store) FindEmeaInlandWarrantyByVesselName(ctx context.Context, vesselName string) ([]EmeaInlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, reserve_amount, sum_insured, vessel_name, tax_amount
		FROM qnm.emea_inland_warranty WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandWarrantyByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandWarranty
	for rows.Next() {
		var r EmeaInlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.ReserveAmount, &r.SumInsured, &r.VesselName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandWarrantyWithinLimit3 reconciles emea inland warranty when the vessel changes flag.
func IsEmeaInlandWarrantyWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaInlandWarrantyWithinLimit4 reconciles emea inland warranty when the surveyor report arrives.
func IsEmeaInlandWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandWarrantyWithinAuthority5 flags emea inland warranty for the quarter-end accrual.
func IsEmeaInlandWarrantyWithinAuthority5(amount float64, ceiling float64) bool {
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

