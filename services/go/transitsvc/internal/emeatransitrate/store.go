// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitRateByRateNo returns every emea transit rate matching the rate no.
func (s *Store) FindEmeaTransitRateByRateNo(ctx context.Context, rateNo string) ([]EmeaTransitRate, error) {
	const q = `SELECT rate_no, transit_ref, cancelled_flag, gross_weight_kg, rate_pct, created_ts
		FROM qnm.emea_transit_rate WHERE rate_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRate
	for rows.Next() {
		var r EmeaTransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.CancelledFlag, &r.GrossWeightKg, &r.RatePct, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRateWithinTolerance validates emea transit rate after the broker amends the slip.
func IsEmeaTransitRateWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaTransitRateByVoyageRef returns every emea transit rate matching the voyage ref.
func (s *Store) FindEmeaTransitRateByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaTransitRate, error) {
	const q = `SELECT rate_no, transit_ref, cancelled_flag, gross_weight_kg, rate_pct, created_ts
		FROM qnm.emea_transit_rate WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRateByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRate
	for rows.Next() {
		var r EmeaTransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.CancelledFlag, &r.GrossWeightKg, &r.RatePct, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRateWithinAuthority re-rates emea transit rate for the quarter-end accrual.
func IsEmeaTransitRateWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaTransitRateByRateNo2 returns every emea transit rate matching the rate no.
func (s *Store) FindEmeaTransitRateByRateNo2(ctx context.Context, rateNo string) ([]EmeaTransitRate, error) {
	const q = `SELECT rate_no, transit_ref, cancelled_flag, gross_weight_kg, rate_pct, created_ts
		FROM qnm.emea_transit_rate WHERE rate_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRateByRateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRate
	for rows.Next() {
		var r EmeaTransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.CancelledFlag, &r.GrossWeightKg, &r.RatePct, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRateByCreatedTs returns every emea transit rate matching the created ts.
func (s *Store) FindEmeaTransitRateByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaTransitRate, error) {
	const q = `SELECT rate_no, transit_ref, cancelled_flag, gross_weight_kg, rate_pct, created_ts
		FROM qnm.emea_transit_rate WHERE created_ts = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRateByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRate
	for rows.Next() {
		var r EmeaTransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.CancelledFlag, &r.GrossWeightKg, &r.RatePct, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

