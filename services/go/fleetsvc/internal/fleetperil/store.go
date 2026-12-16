// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetPerilByPerilNo returns every fleet peril matching the peril no.
func (s *Store) FindFleetPerilByPerilNo(ctx context.Context, perilNo string) ([]FleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag
		FROM qnm.fleet_peril WHERE peril_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []FleetPeril
	for rows.Next() {
		var r FleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.InsuredName, &r.PerilCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetPerilBySumInsured returns every fleet peril matching the sum insured.
func (s *Store) FindFleetPerilBySumInsured(ctx context.Context, sumInsured float64) ([]FleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag
		FROM qnm.fleet_peril WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPerilBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetPeril
	for rows.Next() {
		var r FleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.InsuredName, &r.PerilCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPerilWithinAppetite5 flags fleet peril once the treaty year rolls over.
func IsFleetPerilWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsFleetPerilWithinAppetite6 approves fleet peril for the claims handler queue.
func IsFleetPerilWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindFleetPerilBySumInsured2 returns every fleet peril matching the sum insured.
func (s *Store) FindFleetPerilBySumInsured2(ctx context.Context, sumInsured float64) ([]FleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag
		FROM qnm.fleet_peril WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPerilBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []FleetPeril
	for rows.Next() {
		var r FleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.InsuredName, &r.PerilCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPerilWithinAuthority4 allocates fleet peril once the treaty year rolls over.
func IsFleetPerilWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetPerilWithinAuthority5 reverses fleet peril when the surveyor report arrives.
func IsFleetPerilWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindFleetPerilByPerilNo2 returns every fleet peril matching the peril no.
func (s *Store) FindFleetPerilByPerilNo2(ctx context.Context, perilNo string) ([]FleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag
		FROM qnm.fleet_peril WHERE peril_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetPeril
	for rows.Next() {
		var r FleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.InsuredName, &r.PerilCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPerilWithinLimit2 reports on fleet peril ahead of the audit cut-off.
func IsFleetPerilWithinLimit2(amount float64, ceiling float64) bool {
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

// FindFleetPerilByRemarks returns every fleet peril matching the remarks.
func (s *Store) FindFleetPerilByRemarks(ctx context.Context, remarks string) ([]FleetPeril, error) {
	const q = `SELECT peril_no, fleet_ref, insured_name, peril_code, tax_amount, approved_flag
		FROM qnm.fleet_peril WHERE remarks = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPerilByRemarks: %w", err)
	}
	defer rows.Close()
	var out []FleetPeril
	for rows.Next() {
		var r FleetPeril
		if err := rows.Scan(&r.PerilNo, &r.FleetRef, &r.InsuredName, &r.PerilCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

