// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCommissionByCommissionNo returns every fleet commission matching the commission no.
func (s *Store) FindFleetCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]FleetCommission, error) {
	const q = `SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref
		FROM qnm.fleet_commission WHERE commission_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCommission
	for rows.Next() {
		var r FleetCommission
		if err := rows.Scan(&r.CommissionNo, &r.FleetRef, &r.InsuredName, &r.GrossAmount, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCommissionByCreatedBy returns every fleet commission matching the created by.
func (s *Store) FindFleetCommissionByCreatedBy(ctx context.Context, createdBy string) ([]FleetCommission, error) {
	const q = `SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref
		FROM qnm.fleet_commission WHERE created_by = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCommissionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []FleetCommission
	for rows.Next() {
		var r FleetCommission
		if err := rows.Scan(&r.CommissionNo, &r.FleetRef, &r.InsuredName, &r.GrossAmount, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCommissionByQuantity returns every fleet commission matching the quantity.
func (s *Store) FindFleetCommissionByQuantity(ctx context.Context, quantity int) ([]FleetCommission, error) {
	const q = `SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref
		FROM qnm.fleet_commission WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCommissionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetCommission
	for rows.Next() {
		var r FleetCommission
		if err := rows.Scan(&r.CommissionNo, &r.FleetRef, &r.InsuredName, &r.GrossAmount, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCommissionByQuantity2 returns every fleet commission matching the quantity.
func (s *Store) FindFleetCommissionByQuantity2(ctx context.Context, quantity int) ([]FleetCommission, error) {
	const q = `SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref
		FROM qnm.fleet_commission WHERE quantity = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCommissionByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []FleetCommission
	for rows.Next() {
		var r FleetCommission
		if err := rows.Scan(&r.CommissionNo, &r.FleetRef, &r.InsuredName, &r.GrossAmount, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCommissionWithinTolerance2 reconciles fleet commission once the treaty year rolls over.
func IsFleetCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

