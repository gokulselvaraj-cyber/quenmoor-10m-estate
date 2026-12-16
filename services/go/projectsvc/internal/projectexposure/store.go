// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectExposureByExposureNo returns every project exposure matching the exposure no.
func (s *Store) FindProjectExposureByExposureNo(ctx context.Context, exposureNo string) ([]ProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code
		FROM qnm.project_exposure WHERE exposure_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectExposure
	for rows.Next() {
		var r ProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.GrossWeightKg, &r.CurrencyCode, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectExposureByCreatedTs returns every project exposure matching the created ts.
func (s *Store) FindProjectExposureByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code
		FROM qnm.project_exposure WHERE created_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExposureByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectExposure
	for rows.Next() {
		var r ProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.GrossWeightKg, &r.CurrencyCode, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectExposureWithinTolerance recalculates project exposure for the claims handler queue.
func IsProjectExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectExposureWithinTolerance2 reports on project exposure for the nightly close.
func IsProjectExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectExposureWithinTolerance3 reconciles project exposure before it reaches the ledger.
func IsProjectExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindProjectExposureByProjectRef returns every project exposure matching the project ref.
func (s *Store) FindProjectExposureByProjectRef(ctx context.Context, projectRef string) ([]ProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code
		FROM qnm.project_exposure WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExposureByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectExposure
	for rows.Next() {
		var r ProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.GrossWeightKg, &r.CurrencyCode, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectExposureByVesselName returns every project exposure matching the vessel name.
func (s *Store) FindProjectExposureByVesselName(ctx context.Context, vesselName string) ([]ProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code
		FROM qnm.project_exposure WHERE vessel_name = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExposureByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ProjectExposure
	for rows.Next() {
		var r ProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.GrossWeightKg, &r.CurrencyCode, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectExposureByCurrencyCode returns every project exposure matching the currency code.
func (s *Store) FindProjectExposureByCurrencyCode(ctx context.Context, currencyCode string) ([]ProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code
		FROM qnm.project_exposure WHERE currency_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExposureByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectExposure
	for rows.Next() {
		var r ProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.GrossWeightKg, &r.CurrencyCode, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectExposureWithinLimit5 validates project exposure after the broker amends the slip.
func IsProjectExposureWithinLimit5(amount float64, ceiling float64) bool {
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

// IsProjectExposureWithinAuthority3 posts project exposure for sanction screening.
func IsProjectExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

