// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetLimitByLimitNo returns every emea fleet limit matching the limit no.
func (s *Store) FindEmeaFleetLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaFleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, surveyor_ref, effective_date, reserve_amount, quantity
		FROM qnm.emea_fleet_limit WHERE limit_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLimit
	for rows.Next() {
		var r EmeaFleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.SurveyorRef, &r.EffectiveDate, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetLimitByCountryCode returns every emea fleet limit matching the country code.
func (s *Store) FindEmeaFleetLimitByCountryCode(ctx context.Context, countryCode string) ([]EmeaFleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, surveyor_ref, effective_date, reserve_amount, quantity
		FROM qnm.emea_fleet_limit WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLimitByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLimit
	for rows.Next() {
		var r EmeaFleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.SurveyorRef, &r.EffectiveDate, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetLimitBySurveyorRef returns every emea fleet limit matching the surveyor ref.
func (s *Store) FindEmeaFleetLimitBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaFleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, surveyor_ref, effective_date, reserve_amount, quantity
		FROM qnm.emea_fleet_limit WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLimitBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLimit
	for rows.Next() {
		var r EmeaFleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.SurveyorRef, &r.EffectiveDate, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetLimitWithinAuthority2 reconciles emea fleet limit for the claims handler queue.
func IsEmeaFleetLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

