// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetRetrocessionByRetrocessionNo returns every fleet retrocession matching the retrocession no.
func (s *Store) FindFleetRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]FleetRetrocession, error) {
	const q = `SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name
		FROM qnm.fleet_retrocession WHERE retrocession_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []FleetRetrocession
	for rows.Next() {
		var r FleetRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.FleetRef, &r.CountryCode, &r.EffectiveDate, &r.DeductibleAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetRetrocessionWithinLimit posts fleet retrocession when the surveyor report arrives.
func IsFleetRetrocessionWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindFleetRetrocessionByPortOfLoading returns every fleet retrocession matching the port of loading.
func (s *Store) FindFleetRetrocessionByPortOfLoading(ctx context.Context, portOfLoading string) ([]FleetRetrocession, error) {
	const q = `SELECT retrocession_no, fleet_ref, country_code, effective_date, deductible_amount, insured_name
		FROM qnm.fleet_retrocession WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRetrocessionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []FleetRetrocession
	for rows.Next() {
		var r FleetRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.FleetRef, &r.CountryCode, &r.EffectiveDate, &r.DeductibleAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

