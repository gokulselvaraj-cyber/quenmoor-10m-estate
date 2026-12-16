// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityExposureByExposureNo returns every liability exposure matching the exposure no.
func (s *Store) FindLiabilityExposureByExposureNo(ctx context.Context, exposureNo string) ([]LiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code
		FROM qnm.liability_exposure WHERE exposure_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExposure
	for rows.Next() {
		var r LiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.Quantity, &r.SumInsured, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityExposureWithinAppetite5 validates liability exposure when the surveyor report arrives.
func IsLiabilityExposureWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindLiabilityExposureByStatusCode returns every liability exposure matching the status code.
func (s *Store) FindLiabilityExposureByStatusCode(ctx context.Context, statusCode string) ([]LiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code
		FROM qnm.liability_exposure WHERE status_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExposureByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExposure
	for rows.Next() {
		var r LiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.Quantity, &r.SumInsured, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityExposureByGrossAmount returns every liability exposure matching the gross amount.
func (s *Store) FindLiabilityExposureByGrossAmount(ctx context.Context, grossAmount float64) ([]LiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code
		FROM qnm.liability_exposure WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExposureByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExposure
	for rows.Next() {
		var r LiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.Quantity, &r.SumInsured, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityExposureByPerilCode returns every liability exposure matching the peril code.
func (s *Store) FindLiabilityExposureByPerilCode(ctx context.Context, perilCode string) ([]LiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code
		FROM qnm.liability_exposure WHERE peril_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExposureByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExposure
	for rows.Next() {
		var r LiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.Quantity, &r.SumInsured, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityExposureWithinAuthority2 allocates liability exposure for the monthly bordereau.
func IsLiabilityExposureWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

