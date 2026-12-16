// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetBinderByBinderNo returns every fleet binder matching the binder no.
func (s *Store) FindFleetBinderByBinderNo(ctx context.Context, binderNo string) ([]FleetBinder, error) {
	const q = `SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref
		FROM qnm.fleet_binder WHERE binder_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []FleetBinder
	for rows.Next() {
		var r FleetBinder
		if err := rows.Scan(&r.BinderNo, &r.FleetRef, &r.Quantity, &r.SettlementDate, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetBinderWithinAuthority5 screens fleet binder for the claims handler queue.
func IsFleetBinderWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindFleetBinderBySumInsured returns every fleet binder matching the sum insured.
func (s *Store) FindFleetBinderBySumInsured(ctx context.Context, sumInsured float64) ([]FleetBinder, error) {
	const q = `SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref
		FROM qnm.fleet_binder WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBinderBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetBinder
	for rows.Next() {
		var r FleetBinder
		if err := rows.Scan(&r.BinderNo, &r.FleetRef, &r.Quantity, &r.SettlementDate, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetBinderWithinAppetite2 reverses fleet binder when the surveyor report arrives.
func IsFleetBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindFleetBinderByQuantity returns every fleet binder matching the quantity.
func (s *Store) FindFleetBinderByQuantity(ctx context.Context, quantity int) ([]FleetBinder, error) {
	const q = `SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref
		FROM qnm.fleet_binder WHERE quantity = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBinderByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetBinder
	for rows.Next() {
		var r FleetBinder
		if err := rows.Scan(&r.BinderNo, &r.FleetRef, &r.Quantity, &r.SettlementDate, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetBinderWithinTolerance3 screens fleet binder for the claims handler queue.
func IsFleetBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindFleetBinderByBrokerRef returns every fleet binder matching the broker ref.
func (s *Store) FindFleetBinderByBrokerRef(ctx context.Context, brokerRef string) ([]FleetBinder, error) {
	const q = `SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref
		FROM qnm.fleet_binder WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBinderByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []FleetBinder
	for rows.Next() {
		var r FleetBinder
		if err := rows.Scan(&r.BinderNo, &r.FleetRef, &r.Quantity, &r.SettlementDate, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetBinderWithinAuthority6 archives fleet binder for the quarter-end accrual.
func IsFleetBinderWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsFleetBinderWithinTolerance4 flags fleet binder before it reaches the ledger.
func IsFleetBinderWithinTolerance4(amount float64, ceiling float64) bool {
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

