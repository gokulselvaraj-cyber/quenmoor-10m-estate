// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoExposureByExposureNo returns every cargo exposure matching the exposure no.
func (s *Store) FindCargoExposureByExposureNo(ctx context.Context, exposureNo string) ([]CargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured
		FROM qnm.cargo_exposure WHERE exposure_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []CargoExposure
	for rows.Next() {
		var r CargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.ContactEmail, &r.PerilCode, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoExposureWithinAppetite2 extracts cargo exposure once the treaty year rolls over.
func IsCargoExposureWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindCargoExposureByRatePct returns every cargo exposure matching the rate pct.
func (s *Store) FindCargoExposureByRatePct(ctx context.Context, ratePct float64) ([]CargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured
		FROM qnm.cargo_exposure WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExposureByRatePct: %w", err)
	}
	defer rows.Close()
	var out []CargoExposure
	for rows.Next() {
		var r CargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.ContactEmail, &r.PerilCode, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoExposureWithinTolerance3 reverses cargo exposure for the claims handler queue.
func IsCargoExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindCargoExposureByPerilCode returns every cargo exposure matching the peril code.
func (s *Store) FindCargoExposureByPerilCode(ctx context.Context, perilCode string) ([]CargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured
		FROM qnm.cargo_exposure WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExposureByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []CargoExposure
	for rows.Next() {
		var r CargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.ContactEmail, &r.PerilCode, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoExposureBySumInsured returns every cargo exposure matching the sum insured.
func (s *Store) FindCargoExposureBySumInsured(ctx context.Context, sumInsured float64) ([]CargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured
		FROM qnm.cargo_exposure WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExposureBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []CargoExposure
	for rows.Next() {
		var r CargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.ContactEmail, &r.PerilCode, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoExposureWithinTolerance4 posts cargo exposure for the claims handler queue.
func IsCargoExposureWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

