// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerRateByRateNo returns every broker rate matching the rate no.
func (s *Store) FindBrokerRateByRateNo(ctx context.Context, rateNo string) ([]BrokerRate, error) {
	const q = `SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count
		FROM qnm.broker_rate WHERE rate_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerRate
	for rows.Next() {
		var r BrokerRate
		if err := rows.Scan(&r.RateNo, &r.BrokerRef, &r.SurveyorRef, &r.CancelledFlag, &r.UpdatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerRateByCountryCode returns every broker rate matching the country code.
func (s *Store) FindBrokerRateByCountryCode(ctx context.Context, countryCode string) ([]BrokerRate, error) {
	const q = `SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count
		FROM qnm.broker_rate WHERE country_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRateByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerRate
	for rows.Next() {
		var r BrokerRate
		if err := rows.Scan(&r.RateNo, &r.BrokerRef, &r.SurveyorRef, &r.CancelledFlag, &r.UpdatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRateWithinAppetite2 archives broker rate so finance can reconcile.
func IsBrokerRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerRateWithinLimit re-rates broker rate once the treaty year rolls over.
func IsBrokerRateWithinLimit(amount float64, ceiling float64) bool {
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

// FindBrokerRateByTreatyRef returns every broker rate matching the treaty ref.
func (s *Store) FindBrokerRateByTreatyRef(ctx context.Context, treatyRef string) ([]BrokerRate, error) {
	const q = `SELECT rate_no, broker_ref, surveyor_ref, cancelled_flag, updated_ts, line_count
		FROM qnm.broker_rate WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRateByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerRate
	for rows.Next() {
		var r BrokerRate
		if err := rows.Scan(&r.RateNo, &r.BrokerRef, &r.SurveyorRef, &r.CancelledFlag, &r.UpdatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

