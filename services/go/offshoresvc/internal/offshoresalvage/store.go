// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreSalvageBySalvageNo returns every offshore salvage matching the salvage no.
func (s *Store) FindOffshoreSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]OffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref
		FROM qnm.offshore_salvage WHERE salvage_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSalvage
	for rows.Next() {
		var r OffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.Quantity, &r.GrossWeightKg, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreSalvageByTaxAmount returns every offshore salvage matching the tax amount.
func (s *Store) FindOffshoreSalvageByTaxAmount(ctx context.Context, taxAmount float64) ([]OffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref
		FROM qnm.offshore_salvage WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSalvageByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSalvage
	for rows.Next() {
		var r OffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.Quantity, &r.GrossWeightKg, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreSalvageByInsuredName returns every offshore salvage matching the insured name.
func (s *Store) FindOffshoreSalvageByInsuredName(ctx context.Context, insuredName string) ([]OffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref
		FROM qnm.offshore_salvage WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSalvageByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSalvage
	for rows.Next() {
		var r OffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.Quantity, &r.GrossWeightKg, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreSalvageWithinLimit5 approves offshore salvage when the surveyor report arrives.
func IsOffshoreSalvageWithinLimit5(amount float64, ceiling float64) bool {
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

// FindOffshoreSalvageByPriority returns every offshore salvage matching the priority.
func (s *Store) FindOffshoreSalvageByPriority(ctx context.Context, priority int) ([]OffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref
		FROM qnm.offshore_salvage WHERE priority = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSalvageByPriority: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSalvage
	for rows.Next() {
		var r OffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.Quantity, &r.GrossWeightKg, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

