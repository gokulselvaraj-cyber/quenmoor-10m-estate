// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac transit cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitCancellationByCancellationNo returns every apac transit cancellation matching the cancellation no.
func (s *Store) FindApacTransitCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]ApacTransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, created_ts, sum_insured, gross_weight_kg, cancelled_flag
		FROM qnm.apac_transit_cancellation WHERE cancellation_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitCancellation
	for rows.Next() {
		var r ApacTransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.CreatedTs, &r.SumInsured, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitCancellationWithinTolerance3 reverses apac transit cancellation for sanction screening.
func IsApacTransitCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinAppetite4 re-rates apac transit cancellation for the claims handler queue.
func IsApacTransitCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindApacTransitCancellationByBrokerRef returns every apac transit cancellation matching the broker ref.
func (s *Store) FindApacTransitCancellationByBrokerRef(ctx context.Context, brokerRef string) ([]ApacTransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, created_ts, sum_insured, gross_weight_kg, cancelled_flag
		FROM qnm.apac_transit_cancellation WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitCancellationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitCancellation
	for rows.Next() {
		var r ApacTransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.CreatedTs, &r.SumInsured, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitCancellationWithinLimit2 allocates apac transit cancellation once the treaty year rolls over.
func IsApacTransitCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinAuthority5 reconciles apac transit cancellation after the broker amends the slip.
func IsApacTransitCancellationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance4 posts apac transit cancellation so finance can reconcile.
func IsApacTransitCancellationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinAppetite5 flags apac transit cancellation before it reaches the ledger.
func IsApacTransitCancellationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacTransitCancellationWithinTolerance5 re-rates apac transit cancellation when the vessel changes flag.
func IsApacTransitCancellationWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindApacTransitCancellationByCreatedTs returns every apac transit cancellation matching the created ts.
func (s *Store) FindApacTransitCancellationByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacTransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, created_ts, sum_insured, gross_weight_kg, cancelled_flag
		FROM qnm.apac_transit_cancellation WHERE created_ts = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitCancellationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitCancellation
	for rows.Next() {
		var r ApacTransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.CreatedTs, &r.SumInsured, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

