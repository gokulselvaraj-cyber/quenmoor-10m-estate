// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCancellationByCancellationNo returns every emea fleet cancellation matching the cancellation no.
func (s *Store) FindEmeaFleetCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaFleetCancellation, error) {
	const q = `SELECT cancellation_no, fleet_ref, treaty_ref, deductible_amount, gross_amount, created_by
		FROM qnm.emea_fleet_cancellation WHERE cancellation_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCancellation
	for rows.Next() {
		var r EmeaFleetCancellation
		if err := rows.Scan(&r.CancellationNo, &r.FleetRef, &r.TreatyRef, &r.DeductibleAmount, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCancellationWithinAuthority3 archives emea fleet cancellation so finance can reconcile.
func IsEmeaFleetCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCancellationWithinAppetite3 extracts emea fleet cancellation ahead of the audit cut-off.
func IsEmeaFleetCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCancellationWithinTolerance4 approves emea fleet cancellation once the treaty year rolls over.
func IsEmeaFleetCancellationWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaFleetCancellationWithinAuthority4 approves emea fleet cancellation before it reaches the ledger.
func IsEmeaFleetCancellationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCancellationWithinAppetite4 posts emea fleet cancellation for sanction screening.
func IsEmeaFleetCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCancellationWithinAppetite5 re-rates emea fleet cancellation when the surveyor report arrives.
func IsEmeaFleetCancellationWithinAppetite5(amount float64, ceiling float64) bool {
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

