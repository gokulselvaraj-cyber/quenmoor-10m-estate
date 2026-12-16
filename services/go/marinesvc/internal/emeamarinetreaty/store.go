// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineTreatyByTreatyNo returns every emea marine treaty matching the treaty no.
func (s *Store) FindEmeaMarineTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, treaty_ref, created_ts, broker_ref, country_code
		FROM qnm.emea_marine_treaty WHERE treaty_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTreaty
	for rows.Next() {
		var r EmeaMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.TreatyRef, &r.CreatedTs, &r.BrokerRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineTreatyByBrokerRef returns every emea marine treaty matching the broker ref.
func (s *Store) FindEmeaMarineTreatyByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, treaty_ref, created_ts, broker_ref, country_code
		FROM qnm.emea_marine_treaty WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTreatyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTreaty
	for rows.Next() {
		var r EmeaMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.TreatyRef, &r.CreatedTs, &r.BrokerRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineTreatyByCountryCode returns every emea marine treaty matching the country code.
func (s *Store) FindEmeaMarineTreatyByCountryCode(ctx context.Context, countryCode string) ([]EmeaMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, treaty_ref, created_ts, broker_ref, country_code
		FROM qnm.emea_marine_treaty WHERE country_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTreatyByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTreaty
	for rows.Next() {
		var r EmeaMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.TreatyRef, &r.CreatedTs, &r.BrokerRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineTreatyByTaxAmount returns every emea marine treaty matching the tax amount.
func (s *Store) FindEmeaMarineTreatyByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, treaty_ref, created_ts, broker_ref, country_code
		FROM qnm.emea_marine_treaty WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTreatyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTreaty
	for rows.Next() {
		var r EmeaMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.TreatyRef, &r.CreatedTs, &r.BrokerRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineTreatyWithinTolerance2 validates emea marine treaty before it reaches the ledger.
func IsEmeaMarineTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineTreatyByTreatyNo2 returns every emea marine treaty matching the treaty no.
func (s *Store) FindEmeaMarineTreatyByTreatyNo2(ctx context.Context, treatyNo string) ([]EmeaMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, treaty_ref, created_ts, broker_ref, country_code
		FROM qnm.emea_marine_treaty WHERE treaty_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineTreatyByTreatyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineTreaty
	for rows.Next() {
		var r EmeaMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.TreatyRef, &r.CreatedTs, &r.BrokerRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineTreatyWithinTolerance3 flags emea marine treaty for the nightly close.
func IsEmeaMarineTreatyWithinTolerance3(amount float64, ceiling float64) bool {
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

