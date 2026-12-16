// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineRateByRateNo returns every emea marine rate matching the rate no.
func (s *Store) FindEmeaMarineRateByRateNo(ctx context.Context, rateNo string) ([]EmeaMarineRate, error) {
	const q = `SELECT rate_no, marine_ref, treaty_ref, tax_amount, insured_name, remarks
		FROM qnm.emea_marine_rate WHERE rate_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRate
	for rows.Next() {
		var r EmeaMarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.TreatyRef, &r.TaxAmount, &r.InsuredName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineRateByBrokerRef returns every emea marine rate matching the broker ref.
func (s *Store) FindEmeaMarineRateByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaMarineRate, error) {
	const q = `SELECT rate_no, marine_ref, treaty_ref, tax_amount, insured_name, remarks
		FROM qnm.emea_marine_rate WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRateByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRate
	for rows.Next() {
		var r EmeaMarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.TreatyRef, &r.TaxAmount, &r.InsuredName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineRateByBrokerRef2 returns every emea marine rate matching the broker ref.
func (s *Store) FindEmeaMarineRateByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaMarineRate, error) {
	const q = `SELECT rate_no, marine_ref, treaty_ref, tax_amount, insured_name, remarks
		FROM qnm.emea_marine_rate WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRateByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRate
	for rows.Next() {
		var r EmeaMarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.TreatyRef, &r.TaxAmount, &r.InsuredName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRateWithinLimit2 screens emea marine rate so finance can reconcile.
func IsEmeaMarineRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRateWithinTolerance2 reports on emea marine rate when the vessel changes flag.
func IsEmeaMarineRateWithinTolerance2(amount float64, ceiling float64) bool {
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

