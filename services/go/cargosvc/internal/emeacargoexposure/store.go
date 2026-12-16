// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoExposureByExposureNo returns every emea cargo exposure matching the exposure no.
func (s *Store) FindEmeaCargoExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaCargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, port_of_loading, updated_ts, currency_code, expiry_date
		FROM qnm.emea_cargo_exposure WHERE exposure_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExposure
	for rows.Next() {
		var r EmeaCargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.PortOfLoading, &r.UpdatedTs, &r.CurrencyCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoExposureByStatusCode returns every emea cargo exposure matching the status code.
func (s *Store) FindEmeaCargoExposureByStatusCode(ctx context.Context, statusCode string) ([]EmeaCargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, port_of_loading, updated_ts, currency_code, expiry_date
		FROM qnm.emea_cargo_exposure WHERE status_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExposureByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExposure
	for rows.Next() {
		var r EmeaCargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.PortOfLoading, &r.UpdatedTs, &r.CurrencyCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoExposureWithinTolerance3 screens emea cargo exposure for the quarter-end accrual.
func IsEmeaCargoExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoExposureBySettlementDate returns every emea cargo exposure matching the settlement date.
func (s *Store) FindEmeaCargoExposureBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaCargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, port_of_loading, updated_ts, currency_code, expiry_date
		FROM qnm.emea_cargo_exposure WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExposureBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExposure
	for rows.Next() {
		var r EmeaCargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.PortOfLoading, &r.UpdatedTs, &r.CurrencyCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoExposureByCargoRef returns every emea cargo exposure matching the cargo ref.
func (s *Store) FindEmeaCargoExposureByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, port_of_loading, updated_ts, currency_code, expiry_date
		FROM qnm.emea_cargo_exposure WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExposureByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExposure
	for rows.Next() {
		var r EmeaCargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.PortOfLoading, &r.UpdatedTs, &r.CurrencyCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoExposureByCargoRef2 returns every emea cargo exposure matching the cargo ref.
func (s *Store) FindEmeaCargoExposureByCargoRef2(ctx context.Context, cargoRef string) ([]EmeaCargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, port_of_loading, updated_ts, currency_code, expiry_date
		FROM qnm.emea_cargo_exposure WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExposureByCargoRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExposure
	for rows.Next() {
		var r EmeaCargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.PortOfLoading, &r.UpdatedTs, &r.CurrencyCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoExposureWithinLimit reports on emea cargo exposure when the vessel changes flag.
func IsEmeaCargoExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinLimit2 enriches emea cargo exposure when the surveyor report arrives.
func IsEmeaCargoExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoExposureByStatusCode2 returns every emea cargo exposure matching the status code.
func (s *Store) FindEmeaCargoExposureByStatusCode2(ctx context.Context, statusCode string) ([]EmeaCargoExposure, error) {
	const q = `SELECT exposure_no, cargo_ref, port_of_loading, updated_ts, currency_code, expiry_date
		FROM qnm.emea_cargo_exposure WHERE status_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExposureByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExposure
	for rows.Next() {
		var r EmeaCargoExposure
		if err := rows.Scan(&r.ExposureNo, &r.CargoRef, &r.PortOfLoading, &r.UpdatedTs, &r.CurrencyCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

