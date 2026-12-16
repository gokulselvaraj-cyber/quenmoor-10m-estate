// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreExposureByExposureNo returns every emea offshore exposure matching the exposure no.
func (s *Store) FindEmeaOffshoreExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE exposure_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreExposureWithinAppetite3 reconciles emea offshore exposure once the treaty year rolls over.
func IsEmeaOffshoreExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreExposureByReserveAmount returns every emea offshore exposure matching the reserve amount.
func (s *Store) FindEmeaOffshoreExposureByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreExposureWithinAppetite4 flags emea offshore exposure once the treaty year rolls over.
func IsEmeaOffshoreExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreExposureByReserveAmount2 returns every emea offshore exposure matching the reserve amount.
func (s *Store) FindEmeaOffshoreExposureByReserveAmount2(ctx context.Context, reserveAmount float64) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExposureByCurrencyCode returns every emea offshore exposure matching the currency code.
func (s *Store) FindEmeaOffshoreExposureByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExposureByCurrencyCode2 returns every emea offshore exposure matching the currency code.
func (s *Store) FindEmeaOffshoreExposureByCurrencyCode2(ctx context.Context, currencyCode string) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExposureByOffshoreRef returns every emea offshore exposure matching the offshore ref.
func (s *Store) FindEmeaOffshoreExposureByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExposureByCurrencyCode3 returns every emea offshore exposure matching the currency code.
func (s *Store) FindEmeaOffshoreExposureByCurrencyCode3(ctx context.Context, currencyCode string) ([]EmeaOffshoreExposure, error) {
	const q = `SELECT exposure_no, offshore_ref, gross_amount, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.emea_offshore_exposure WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExposureByCurrencyCode3: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExposure
	for rows.Next() {
		var r EmeaOffshoreExposure
		if err := rows.Scan(&r.ExposureNo, &r.OffshoreRef, &r.GrossAmount, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

