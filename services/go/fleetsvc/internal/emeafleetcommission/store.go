// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCommissionByCommissionNo returns every emea fleet commission matching the commission no.
func (s *Store) FindEmeaFleetCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaFleetCommission, error) {
	const q = `SELECT commission_no, fleet_ref, gross_amount, priority, vessel_name, updated_ts
		FROM qnm.emea_fleet_commission WHERE commission_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCommission
	for rows.Next() {
		var r EmeaFleetCommission
		if err := rows.Scan(&r.CommissionNo, &r.FleetRef, &r.GrossAmount, &r.Priority, &r.VesselName, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCommissionWithinTolerance2 reconciles emea fleet commission before it reaches the ledger.
func IsEmeaFleetCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetCommissionByGrossWeightKg returns every emea fleet commission matching the gross weight kg.
func (s *Store) FindEmeaFleetCommissionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaFleetCommission, error) {
	const q = `SELECT commission_no, fleet_ref, gross_amount, priority, vessel_name, updated_ts
		FROM qnm.emea_fleet_commission WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCommissionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCommission
	for rows.Next() {
		var r EmeaFleetCommission
		if err := rows.Scan(&r.CommissionNo, &r.FleetRef, &r.GrossAmount, &r.Priority, &r.VesselName, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCommissionWithinAuthority2 archives emea fleet commission for sanction screening.
func IsEmeaFleetCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCommissionWithinAuthority3 recalculates emea fleet commission when the vessel changes flag.
func IsEmeaFleetCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

