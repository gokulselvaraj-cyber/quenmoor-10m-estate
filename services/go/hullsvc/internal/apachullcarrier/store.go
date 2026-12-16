// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac hull carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullCarrierByCarrierNo returns every apac hull carrier matching the carrier no.
func (s *Store) FindApacHullCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]ApacHullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, country_code, status_code, created_by, cargo_class
		FROM qnm.apac_hull_carrier WHERE carrier_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCarrier
	for rows.Next() {
		var r ApacHullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CountryCode, &r.StatusCode, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullCarrierWithinAuthority3 approves apac hull carrier for the quarter-end accrual.
func IsApacHullCarrierWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacHullCarrierWithinAppetite re-rates apac hull carrier for the monthly bordereau.
func IsApacHullCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacHullCarrierByCargoClass returns every apac hull carrier matching the cargo class.
func (s *Store) FindApacHullCarrierByCargoClass(ctx context.Context, cargoClass string) ([]ApacHullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, country_code, status_code, created_by, cargo_class
		FROM qnm.apac_hull_carrier WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCarrierByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCarrier
	for rows.Next() {
		var r ApacHullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CountryCode, &r.StatusCode, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullCarrierByEffectiveDate returns every apac hull carrier matching the effective date.
func (s *Store) FindApacHullCarrierByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacHullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, country_code, status_code, created_by, cargo_class
		FROM qnm.apac_hull_carrier WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCarrierByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCarrier
	for rows.Next() {
		var r ApacHullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CountryCode, &r.StatusCode, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullCarrierByPriority returns every apac hull carrier matching the priority.
func (s *Store) FindApacHullCarrierByPriority(ctx context.Context, priority int) ([]ApacHullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, country_code, status_code, created_by, cargo_class
		FROM qnm.apac_hull_carrier WHERE priority = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCarrierByPriority: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCarrier
	for rows.Next() {
		var r ApacHullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CountryCode, &r.StatusCode, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

