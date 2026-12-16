// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCancellationByCancellationNo returns every inland cancellation matching the cancellation no.
func (s *Store) FindInlandCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]InlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct
		FROM qnm.inland_cancellation WHERE cancellation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCancellation
	for rows.Next() {
		var r InlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.CreatedTs, &r.InsuredName, &r.LineCount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandCancellationByCancellationNo2 returns every inland cancellation matching the cancellation no.
func (s *Store) FindInlandCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]InlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct
		FROM qnm.inland_cancellation WHERE cancellation_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandCancellation
	for rows.Next() {
		var r InlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.CreatedTs, &r.InsuredName, &r.LineCount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCancellationWithinLimit3 reverses inland cancellation so finance can reconcile.
func IsInlandCancellationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandCancellationByPortOfDischarge returns every inland cancellation matching the port of discharge.
func (s *Store) FindInlandCancellationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]InlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct
		FROM qnm.inland_cancellation WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCancellationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []InlandCancellation
	for rows.Next() {
		var r InlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.CreatedTs, &r.InsuredName, &r.LineCount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCancellationWithinLimit4 extracts inland cancellation after the broker amends the slip.
func IsInlandCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandCancellationWithinAuthority5 re-rates inland cancellation when the vessel changes flag.
func IsInlandCancellationWithinAuthority5(amount float64, ceiling float64) bool {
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

