// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandExposureByExposureNo returns every inland exposure matching the exposure no.
func (s *Store) FindInlandExposureByExposureNo(ctx context.Context, exposureNo string) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE exposure_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExposureByReserveAmount returns every inland exposure matching the reserve amount.
func (s *Store) FindInlandExposureByReserveAmount(ctx context.Context, reserveAmount float64) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandExposureWithinAuthority3 reports on inland exposure for the claims handler queue.
func IsInlandExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindInlandExposureBySettlementDate returns every inland exposure matching the settlement date.
func (s *Store) FindInlandExposureBySettlementDate(ctx context.Context, settlementDate time.Time) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExposureByBrokerRef returns every inland exposure matching the broker ref.
func (s *Store) FindInlandExposureByBrokerRef(ctx context.Context, brokerRef string) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExposureBySettlementDate2 returns every inland exposure matching the settlement date.
func (s *Store) FindInlandExposureBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExposureBySettlementDate3 returns every inland exposure matching the settlement date.
func (s *Store) FindInlandExposureBySettlementDate3(ctx context.Context, settlementDate time.Time) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureBySettlementDate3: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExposureBySettlementDate4 returns every inland exposure matching the settlement date.
func (s *Store) FindInlandExposureBySettlementDate4(ctx context.Context, settlementDate time.Time) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureBySettlementDate4: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExposureByCancelledFlag returns every inland exposure matching the cancelled flag.
func (s *Store) FindInlandExposureByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]InlandExposure, error) {
	const q = `SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date
		FROM qnm.inland_exposure WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExposureByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandExposure
	for rows.Next() {
		var r InlandExposure
		if err := rows.Scan(&r.ExposureNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

