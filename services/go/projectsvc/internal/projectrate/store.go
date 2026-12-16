// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectRateByRateNo returns every project rate matching the rate no.
func (s *Store) FindProjectRateByRateNo(ctx context.Context, rateNo string) ([]ProjectRate, error) {
	const q = `SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code
		FROM qnm.project_rate WHERE rate_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectRate
	for rows.Next() {
		var r ProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.PortOfLoading, &r.GrossWeightKg, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectRateByBrokerRef returns every project rate matching the broker ref.
func (s *Store) FindProjectRateByBrokerRef(ctx context.Context, brokerRef string) ([]ProjectRate, error) {
	const q = `SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code
		FROM qnm.project_rate WHERE broker_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRateByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectRate
	for rows.Next() {
		var r ProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.PortOfLoading, &r.GrossWeightKg, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectRateByVoyageRef returns every project rate matching the voyage ref.
func (s *Store) FindProjectRateByVoyageRef(ctx context.Context, voyageRef string) ([]ProjectRate, error) {
	const q = `SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code
		FROM qnm.project_rate WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRateByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectRate
	for rows.Next() {
		var r ProjectRate
		if err := rows.Scan(&r.RateNo, &r.ProjectRef, &r.PortOfLoading, &r.GrossWeightKg, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectRateWithinLimit2 reverses project rate when the surveyor report arrives.
func IsProjectRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectRateWithinAppetite archives project rate for the claims handler queue.
func IsProjectRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectRateWithinAuthority reconciles project rate for sanction screening.
func IsProjectRateWithinAuthority(amount float64, ceiling float64) bool {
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

