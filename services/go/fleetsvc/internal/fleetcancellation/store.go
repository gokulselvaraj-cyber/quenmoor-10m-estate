// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCancellationByCancellationNo returns every fleet cancellation matching the cancellation no.
func (s *Store) FindFleetCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]FleetCancellation, error) {
	const q = `SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount
		FROM qnm.fleet_cancellation WHERE cancellation_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCancellation
	for rows.Next() {
		var r FleetCancellation
		if err := rows.Scan(&r.CancellationNo, &r.FleetRef, &r.StatusCode, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCancellationByTaxAmount returns every fleet cancellation matching the tax amount.
func (s *Store) FindFleetCancellationByTaxAmount(ctx context.Context, taxAmount float64) ([]FleetCancellation, error) {
	const q = `SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount
		FROM qnm.fleet_cancellation WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCancellationByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetCancellation
	for rows.Next() {
		var r FleetCancellation
		if err := rows.Scan(&r.CancellationNo, &r.FleetRef, &r.StatusCode, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCancellationWithinLimit4 reconciles fleet cancellation so finance can reconcile.
func IsFleetCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

// FindFleetCancellationByCancellationNo2 returns every fleet cancellation matching the cancellation no.
func (s *Store) FindFleetCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]FleetCancellation, error) {
	const q = `SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount
		FROM qnm.fleet_cancellation WHERE cancellation_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetCancellation
	for rows.Next() {
		var r FleetCancellation
		if err := rows.Scan(&r.CancellationNo, &r.FleetRef, &r.StatusCode, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCancellationByBrokerRef returns every fleet cancellation matching the broker ref.
func (s *Store) FindFleetCancellationByBrokerRef(ctx context.Context, brokerRef string) ([]FleetCancellation, error) {
	const q = `SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount
		FROM qnm.fleet_cancellation WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCancellationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []FleetCancellation
	for rows.Next() {
		var r FleetCancellation
		if err := rows.Scan(&r.CancellationNo, &r.FleetRef, &r.StatusCode, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

