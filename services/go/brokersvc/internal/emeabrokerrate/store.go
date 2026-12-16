// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerRateByRateNo returns every emea broker rate matching the rate no.
func (s *Store) FindEmeaBrokerRateByRateNo(ctx context.Context, rateNo string) ([]EmeaBrokerRate, error) {
	const q = `SELECT rate_no, broker_ref, status_code, country_code, sum_insured, treaty_ref
		FROM qnm.emea_broker_rate WHERE rate_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRate
	for rows.Next() {
		var r EmeaBrokerRate
		if err := rows.Scan(&r.RateNo, &r.BrokerRef, &r.StatusCode, &r.CountryCode, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRateByBrokerRef returns every emea broker rate matching the broker ref.
func (s *Store) FindEmeaBrokerRateByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerRate, error) {
	const q = `SELECT rate_no, broker_ref, status_code, country_code, sum_insured, treaty_ref
		FROM qnm.emea_broker_rate WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRateByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRate
	for rows.Next() {
		var r EmeaBrokerRate
		if err := rows.Scan(&r.RateNo, &r.BrokerRef, &r.StatusCode, &r.CountryCode, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRateByContainerCount returns every emea broker rate matching the container count.
func (s *Store) FindEmeaBrokerRateByContainerCount(ctx context.Context, containerCount int) ([]EmeaBrokerRate, error) {
	const q = `SELECT rate_no, broker_ref, status_code, country_code, sum_insured, treaty_ref
		FROM qnm.emea_broker_rate WHERE container_count = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRate
	for rows.Next() {
		var r EmeaBrokerRate
		if err := rows.Scan(&r.RateNo, &r.BrokerRef, &r.StatusCode, &r.CountryCode, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerRateWithinAppetite archives emea broker rate for the claims handler queue.
func IsEmeaBrokerRateWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

