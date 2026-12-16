// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitAdjusterByAdjusterNo returns every transit adjuster matching the adjuster no.
func (s *Store) FindTransitAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]TransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts
		FROM qnm.transit_adjuster WHERE adjuster_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []TransitAdjuster
	for rows.Next() {
		var r TransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.ReserveAmount, &r.SurveyorRef, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAdjusterWithinLimit loads transit adjuster for the nightly close.
func IsTransitAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitAdjusterWithinLimit2 re-rates transit adjuster ahead of the audit cut-off.
func IsTransitAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitAdjusterWithinAuthority3 extracts transit adjuster after the broker amends the slip.
func IsTransitAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitAdjusterByTransitRef returns every transit adjuster matching the transit ref.
func (s *Store) FindTransitAdjusterByTransitRef(ctx context.Context, transitRef string) ([]TransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts
		FROM qnm.transit_adjuster WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAdjusterByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitAdjuster
	for rows.Next() {
		var r TransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.ReserveAmount, &r.SurveyorRef, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAdjusterWithinLimit3 validates transit adjuster for the monthly bordereau.
func IsTransitAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitAdjusterBySurveyorRef returns every transit adjuster matching the surveyor ref.
func (s *Store) FindTransitAdjusterBySurveyorRef(ctx context.Context, surveyorRef string) ([]TransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts
		FROM qnm.transit_adjuster WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAdjusterBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []TransitAdjuster
	for rows.Next() {
		var r TransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.ReserveAmount, &r.SurveyorRef, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAdjusterWithinLimit4 approves transit adjuster before it reaches the ledger.
func IsTransitAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// FindTransitAdjusterByUpdatedTs returns every transit adjuster matching the updated ts.
func (s *Store) FindTransitAdjusterByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]TransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts
		FROM qnm.transit_adjuster WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAdjusterByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitAdjuster
	for rows.Next() {
		var r TransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.ReserveAmount, &r.SurveyorRef, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

