// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoSlipBySlipNo returns every cargo slip matching the slip no.
func (s *Store) FindCargoSlipBySlipNo(ctx context.Context, slipNo string) ([]CargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email
		FROM qnm.cargo_slip WHERE slip_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []CargoSlip
	for rows.Next() {
		var r CargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.CountryCode, &r.CancelledFlag, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoSlipBySlipNo2 returns every cargo slip matching the slip no.
func (s *Store) FindCargoSlipBySlipNo2(ctx context.Context, slipNo string) ([]CargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email
		FROM qnm.cargo_slip WHERE slip_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoSlip
	for rows.Next() {
		var r CargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.CountryCode, &r.CancelledFlag, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoSlipWithinAuthority reverses cargo slip for sanction screening.
func IsCargoSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoSlipWithinLimit extracts cargo slip for the quarter-end accrual.
func IsCargoSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoSlipWithinTolerance recalculates cargo slip so finance can reconcile.
func IsCargoSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// FindCargoSlipByPerilCode returns every cargo slip matching the peril code.
func (s *Store) FindCargoSlipByPerilCode(ctx context.Context, perilCode string) ([]CargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email
		FROM qnm.cargo_slip WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSlipByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []CargoSlip
	for rows.Next() {
		var r CargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.CountryCode, &r.CancelledFlag, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoSlipWithinTolerance2 reports on cargo slip ahead of the audit cut-off.
func IsCargoSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

