// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreRateByRateNo returns every emea offshore rate matching the rate no.
func (s *Store) FindEmeaOffshoreRateByRateNo(ctx context.Context, rateNo string) ([]EmeaOffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, status_code, quantity, tax_amount, treaty_ref
		FROM qnm.emea_offshore_rate WHERE rate_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRate
	for rows.Next() {
		var r EmeaOffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.TaxAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRateWithinAppetite2 archives emea offshore rate when the vessel changes flag.
func IsEmeaOffshoreRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRateWithinAppetite3 approves emea offshore rate when the surveyor report arrives.
func IsEmeaOffshoreRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRateByTaxAmount returns every emea offshore rate matching the tax amount.
func (s *Store) FindEmeaOffshoreRateByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaOffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, status_code, quantity, tax_amount, treaty_ref
		FROM qnm.emea_offshore_rate WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRateByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRate
	for rows.Next() {
		var r EmeaOffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.TaxAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRateWithinAuthority2 reports on emea offshore rate when the vessel changes flag.
func IsEmeaOffshoreRateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRateWithinLimit3 enriches emea offshore rate for sanction screening.
func IsEmeaOffshoreRateWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRateBySurveyorRef returns every emea offshore rate matching the surveyor ref.
func (s *Store) FindEmeaOffshoreRateBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaOffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, status_code, quantity, tax_amount, treaty_ref
		FROM qnm.emea_offshore_rate WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRateBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRate
	for rows.Next() {
		var r EmeaOffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.TaxAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

