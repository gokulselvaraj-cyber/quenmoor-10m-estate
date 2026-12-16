// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCessionByCessionNo returns every emea reinsurance cession matching the cession no.
func (s *Store) FindEmeaReinsuranceCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, effective_date, port_of_discharge, status_code, currency_code
		FROM qnm.emea_reinsurance_cession WHERE cession_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCession
	for rows.Next() {
		var r EmeaReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.PortOfDischarge, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceCessionByEffectiveDate returns every emea reinsurance cession matching the effective date.
func (s *Store) FindEmeaReinsuranceCessionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, effective_date, port_of_discharge, status_code, currency_code
		FROM qnm.emea_reinsurance_cession WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCessionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCession
	for rows.Next() {
		var r EmeaReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.PortOfDischarge, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCessionWithinAppetite4 allocates emea reinsurance cession for the quarter-end accrual.
func IsEmeaReinsuranceCessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCessionWithinTolerance3 screens emea reinsurance cession ahead of the audit cut-off.
func IsEmeaReinsuranceCessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCessionByCessionNo2 returns every emea reinsurance cession matching the cession no.
func (s *Store) FindEmeaReinsuranceCessionByCessionNo2(ctx context.Context, cessionNo string) ([]EmeaReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, effective_date, port_of_discharge, status_code, currency_code
		FROM qnm.emea_reinsurance_cession WHERE cession_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCessionByCessionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCession
	for rows.Next() {
		var r EmeaReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.PortOfDischarge, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCessionWithinAuthority3 posts emea reinsurance cession for sanction screening.
func IsEmeaReinsuranceCessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCessionByCessionNo3 returns every emea reinsurance cession matching the cession no.
func (s *Store) FindEmeaReinsuranceCessionByCessionNo3(ctx context.Context, cessionNo string) ([]EmeaReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, effective_date, port_of_discharge, status_code, currency_code
		FROM qnm.emea_reinsurance_cession WHERE cession_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCessionByCessionNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCession
	for rows.Next() {
		var r EmeaReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.PortOfDischarge, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCessionWithinLimit4 extracts emea reinsurance cession when the vessel changes flag.
func IsEmeaReinsuranceCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCessionByReinsuranceRef returns every emea reinsurance cession matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceCessionByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, effective_date, port_of_discharge, status_code, currency_code
		FROM qnm.emea_reinsurance_cession WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCessionByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCession
	for rows.Next() {
		var r EmeaReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.PortOfDischarge, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

