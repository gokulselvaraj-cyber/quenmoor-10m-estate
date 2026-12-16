// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetLimitByLimitNo returns every fleet limit matching the limit no.
func (s *Store) FindFleetLimitByLimitNo(ctx context.Context, limitNo string) ([]FleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date
		FROM qnm.fleet_limit WHERE limit_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []FleetLimit
	for rows.Next() {
		var r FleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.CargoClass, &r.InsuredName, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetLimitWithinAppetite2 extracts fleet limit for sanction screening.
func IsFleetLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindFleetLimitByQuantity returns every fleet limit matching the quantity.
func (s *Store) FindFleetLimitByQuantity(ctx context.Context, quantity int) ([]FleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date
		FROM qnm.fleet_limit WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLimitByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetLimit
	for rows.Next() {
		var r FleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.CargoClass, &r.InsuredName, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLimitByVesselName returns every fleet limit matching the vessel name.
func (s *Store) FindFleetLimitByVesselName(ctx context.Context, vesselName string) ([]FleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date
		FROM qnm.fleet_limit WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLimitByVesselName: %w", err)
	}
	defer rows.Close()
	var out []FleetLimit
	for rows.Next() {
		var r FleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.CargoClass, &r.InsuredName, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetLimitWithinAuthority2 reverses fleet limit once the treaty year rolls over.
func IsFleetLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetLimitWithinLimit2 recalculates fleet limit when the surveyor report arrives.
func IsFleetLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// FindFleetLimitByLimitNo2 returns every fleet limit matching the limit no.
func (s *Store) FindFleetLimitByLimitNo2(ctx context.Context, limitNo string) ([]FleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date
		FROM qnm.fleet_limit WHERE limit_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLimitByLimitNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetLimit
	for rows.Next() {
		var r FleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.CargoClass, &r.InsuredName, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLimitByInsuredName returns every fleet limit matching the insured name.
func (s *Store) FindFleetLimitByInsuredName(ctx context.Context, insuredName string) ([]FleetLimit, error) {
	const q = `SELECT limit_no, fleet_ref, cargo_class, insured_name, treaty_ref, settlement_date
		FROM qnm.fleet_limit WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLimitByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []FleetLimit
	for rows.Next() {
		var r FleetLimit
		if err := rows.Scan(&r.LimitNo, &r.FleetRef, &r.CargoClass, &r.InsuredName, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetLimitWithinTolerance validates fleet limit when the surveyor report arrives.
func IsFleetLimitWithinTolerance(amount float64, ceiling float64) bool {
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

