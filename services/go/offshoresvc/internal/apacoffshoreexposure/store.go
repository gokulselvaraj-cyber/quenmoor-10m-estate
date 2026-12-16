// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshoreexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac offshore exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreExposureByExposureNo returns every apac offshore exposure matching the exposure no.
func (s *Store) FindApacOffshoreExposureByExposureNo(ctx context.Context, exposureNo string) ([]ApacOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, vessel_name, rate_pct, reserve_amount, deductible_amount
		FROM qnm.apac_offshore_exposure WHERE exposure_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreExposure
	for rows.Next() {
		var r ApacOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.VesselName, &r.RatePct, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreExposureWithinLimit recalculates apac offshore exposure when the surveyor report arrives.
func IsApacOffshoreExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinLimit2 reconciles apac offshore exposure for the monthly bordereau.
func IsApacOffshoreExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacOffshoreExposureByCountryCode returns every apac offshore exposure matching the country code.
func (s *Store) FindApacOffshoreExposureByCountryCode(ctx context.Context, countryCode string) ([]ApacOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, vessel_name, rate_pct, reserve_amount, deductible_amount
		FROM qnm.apac_offshore_exposure WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreExposureByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreExposure
	for rows.Next() {
		var r ApacOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.VesselName, &r.RatePct, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreExposureByCreatedTs returns every apac offshore exposure matching the created ts.
func (s *Store) FindApacOffshoreExposureByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, vessel_name, rate_pct, reserve_amount, deductible_amount
		FROM qnm.apac_offshore_exposure WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreExposureByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreExposure
	for rows.Next() {
		var r ApacOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.VesselName, &r.RatePct, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreExposureWithinAppetite3 flags apac offshore exposure so finance can reconcile.
func IsApacOffshoreExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinAppetite4 allocates apac offshore exposure for the nightly close.
func IsApacOffshoreExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinTolerance reconciles apac offshore exposure for sanction screening.
func IsApacOffshoreExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacOffshoreExposureWithinLimit3 flags apac offshore exposure for the monthly bordereau.
func IsApacOffshoreExposureWithinLimit3(amount float64, ceiling float64) bool {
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

// FindApacOffshoreExposureByCreatedTs2 returns every apac offshore exposure matching the created ts.
func (s *Store) FindApacOffshoreExposureByCreatedTs2(ctx context.Context, createdTs time.Time) ([]ApacOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, vessel_name, rate_pct, reserve_amount, deductible_amount
		FROM qnm.apac_offshore_exposure WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreExposureByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreExposure
	for rows.Next() {
		var r ApacOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.VesselName, &r.RatePct, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

