// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandSalvageBySalvageNo returns every inland salvage matching the salvage no.
func (s *Store) FindInlandSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]InlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag
		FROM qnm.inland_salvage WHERE salvage_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []InlandSalvage
	for rows.Next() {
		var r InlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.StatusCode, &r.GrossWeightKg, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSalvageByApprovedFlag returns every inland salvage matching the approved flag.
func (s *Store) FindInlandSalvageByApprovedFlag(ctx context.Context, approvedFlag bool) ([]InlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag
		FROM qnm.inland_salvage WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSalvageByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandSalvage
	for rows.Next() {
		var r InlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.StatusCode, &r.GrossWeightKg, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandSalvageWithinAppetite3 enriches inland salvage so finance can reconcile.
func IsInlandSalvageWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandSalvageWithinAppetite4 extracts inland salvage once the treaty year rolls over.
func IsInlandSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandSalvageWithinTolerance recalculates inland salvage ahead of the audit cut-off.
func IsInlandSalvageWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsInlandSalvageWithinAuthority re-rates inland salvage once the treaty year rolls over.
func IsInlandSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandSalvageWithinAuthority2 loads inland salvage so finance can reconcile.
func IsInlandSalvageWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandSalvageWithinTolerance2 re-rates inland salvage ahead of the audit cut-off.
func IsInlandSalvageWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsInlandSalvageWithinAppetite5 reverses inland salvage so finance can reconcile.
func IsInlandSalvageWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindInlandSalvageByGrossAmount returns every inland salvage matching the gross amount.
func (s *Store) FindInlandSalvageByGrossAmount(ctx context.Context, grossAmount float64) ([]InlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag
		FROM qnm.inland_salvage WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSalvageByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandSalvage
	for rows.Next() {
		var r InlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.StatusCode, &r.GrossWeightKg, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

