// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreExposureByExposureNo returns every offshore exposure matching the exposure no.
func (s *Store) FindOffshoreExposureByExposureNo(ctx context.Context, exposureNo string) ([]OffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority
		FROM qnm.offshore_exposure WHERE exposure_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExposure
	for rows.Next() {
		var r OffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.SumInsured, &r.PerilCode, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreExposureWithinAuthority2 reconciles offshore exposure for the claims handler queue.
func IsOffshoreExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinTolerance reverses offshore exposure so finance can reconcile.
func IsOffshoreExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreExposureWithinAppetite3 reverses offshore exposure for sanction screening.
func IsOffshoreExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindOffshoreExposureByPortOfLoading returns every offshore exposure matching the port of loading.
func (s *Store) FindOffshoreExposureByPortOfLoading(ctx context.Context, portOfLoading string) ([]OffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority
		FROM qnm.offshore_exposure WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExposureByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExposure
	for rows.Next() {
		var r OffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.SumInsured, &r.PerilCode, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExposureBySumInsured returns every offshore exposure matching the sum insured.
func (s *Store) FindOffshoreExposureBySumInsured(ctx context.Context, sumInsured float64) ([]OffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority
		FROM qnm.offshore_exposure WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExposureBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExposure
	for rows.Next() {
		var r OffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.SumInsured, &r.PerilCode, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExposureByCurrencyCode returns every offshore exposure matching the currency code.
func (s *Store) FindOffshoreExposureByCurrencyCode(ctx context.Context, currencyCode string) ([]OffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority
		FROM qnm.offshore_exposure WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExposureByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExposure
	for rows.Next() {
		var r OffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.SumInsured, &r.PerilCode, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExposureByOffshoreRef returns every offshore exposure matching the offshore ref.
func (s *Store) FindOffshoreExposureByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority
		FROM qnm.offshore_exposure WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExposureByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExposure
	for rows.Next() {
		var r OffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.SumInsured, &r.PerilCode, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

