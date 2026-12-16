// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilitySlipBySlipNo returns every liability slip matching the slip no.
func (s *Store) FindLiabilitySlipBySlipNo(ctx context.Context, slipNo string) ([]LiabilitySlip, error) {
	const q = `SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag
		FROM qnm.liability_slip WHERE slip_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySlip
	for rows.Next() {
		var r LiabilitySlip
		if err := rows.Scan(&r.SlipNo, &r.LiabilityRef, &r.ReserveAmount, &r.ExpiryDate, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilitySlipByCreatedBy returns every liability slip matching the created by.
func (s *Store) FindLiabilitySlipByCreatedBy(ctx context.Context, createdBy string) ([]LiabilitySlip, error) {
	const q = `SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag
		FROM qnm.liability_slip WHERE created_by = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySlipByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySlip
	for rows.Next() {
		var r LiabilitySlip
		if err := rows.Scan(&r.SlipNo, &r.LiabilityRef, &r.ReserveAmount, &r.ExpiryDate, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySlipWithinTolerance reverses liability slip for the nightly close.
func IsLiabilitySlipWithinTolerance(amount float64, ceiling float64) bool {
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

// FindLiabilitySlipByEffectiveDate returns every liability slip matching the effective date.
func (s *Store) FindLiabilitySlipByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]LiabilitySlip, error) {
	const q = `SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag
		FROM qnm.liability_slip WHERE effective_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySlipByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySlip
	for rows.Next() {
		var r LiabilitySlip
		if err := rows.Scan(&r.SlipNo, &r.LiabilityRef, &r.ReserveAmount, &r.ExpiryDate, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilitySlipBySlipNo2 returns every liability slip matching the slip no.
func (s *Store) FindLiabilitySlipBySlipNo2(ctx context.Context, slipNo string) ([]LiabilitySlip, error) {
	const q = `SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag
		FROM qnm.liability_slip WHERE slip_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySlip
	for rows.Next() {
		var r LiabilitySlip
		if err := rows.Scan(&r.SlipNo, &r.LiabilityRef, &r.ReserveAmount, &r.ExpiryDate, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySlipWithinTolerance2 extracts liability slip after the broker amends the slip.
func IsLiabilitySlipWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsLiabilitySlipWithinAppetite3 reconciles liability slip for sanction screening.
func IsLiabilitySlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindLiabilitySlipByLiabilityRef returns every liability slip matching the liability ref.
func (s *Store) FindLiabilitySlipByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilitySlip, error) {
	const q = `SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag
		FROM qnm.liability_slip WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySlipByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySlip
	for rows.Next() {
		var r LiabilitySlip
		if err := rows.Scan(&r.SlipNo, &r.LiabilityRef, &r.ReserveAmount, &r.ExpiryDate, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySlipWithinAppetite4 loads liability slip for the claims handler queue.
func IsLiabilitySlipWithinAppetite4(amount float64, ceiling float64) bool {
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

