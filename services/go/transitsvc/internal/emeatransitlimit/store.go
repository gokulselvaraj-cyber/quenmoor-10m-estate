// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitLimitByLimitNo returns every emea transit limit matching the limit no.
func (s *Store) FindEmeaTransitLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaTransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, effective_date, surveyor_ref, status_code, port_of_discharge
		FROM qnm.emea_transit_limit WHERE limit_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLimit
	for rows.Next() {
		var r EmeaTransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.EffectiveDate, &r.SurveyorRef, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitLimitWithinTolerance2 flags emea transit limit when the vessel changes flag.
func IsEmeaTransitLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLimitWithinLimit2 loads emea transit limit for the claims handler queue.
func IsEmeaTransitLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitLimitByQuantity returns every emea transit limit matching the quantity.
func (s *Store) FindEmeaTransitLimitByQuantity(ctx context.Context, quantity int) ([]EmeaTransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, effective_date, surveyor_ref, status_code, port_of_discharge
		FROM qnm.emea_transit_limit WHERE quantity = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLimitByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLimit
	for rows.Next() {
		var r EmeaTransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.EffectiveDate, &r.SurveyorRef, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLimitByTransitRef returns every emea transit limit matching the transit ref.
func (s *Store) FindEmeaTransitLimitByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, effective_date, surveyor_ref, status_code, port_of_discharge
		FROM qnm.emea_transit_limit WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLimitByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLimit
	for rows.Next() {
		var r EmeaTransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.EffectiveDate, &r.SurveyorRef, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLimitByNetAmount returns every emea transit limit matching the net amount.
func (s *Store) FindEmeaTransitLimitByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, effective_date, surveyor_ref, status_code, port_of_discharge
		FROM qnm.emea_transit_limit WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLimitByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLimit
	for rows.Next() {
		var r EmeaTransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.EffectiveDate, &r.SurveyorRef, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

