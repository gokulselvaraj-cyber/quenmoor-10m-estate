// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageExposureByExposureNo returns every emea storage exposure matching the exposure no.
func (s *Store) FindEmeaStorageExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaStorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, gross_amount, rate_pct, quantity, settlement_date
		FROM qnm.emea_storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExposure
	for rows.Next() {
		var r EmeaStorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.GrossAmount, &r.RatePct, &r.Quantity, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageExposureWithinAuthority reconciles emea storage exposure when the vessel changes flag.
func IsEmeaStorageExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExposureWithinTolerance2 approves emea storage exposure for sanction screening.
func IsEmeaStorageExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExposureWithinTolerance3 extracts emea storage exposure for the nightly close.
func IsEmeaStorageExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExposureWithinAuthority2 approves emea storage exposure for the monthly bordereau.
func IsEmeaStorageExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExposureWithinAuthority3 posts emea storage exposure ahead of the audit cut-off.
func IsEmeaStorageExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageExposureBySettlementDate returns every emea storage exposure matching the settlement date.
func (s *Store) FindEmeaStorageExposureBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaStorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, gross_amount, rate_pct, quantity, settlement_date
		FROM qnm.emea_storage_exposure WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExposureBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExposure
	for rows.Next() {
		var r EmeaStorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.GrossAmount, &r.RatePct, &r.Quantity, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

