// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCancellationByCancellationNo returns every transit cancellation matching the cancellation no.
func (s *Store) FindTransitCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]TransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading
		FROM qnm.transit_cancellation WHERE cancellation_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCancellation
	for rows.Next() {
		var r TransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.InsuredName, &r.ReserveAmount, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCancellationByTransitRef returns every transit cancellation matching the transit ref.
func (s *Store) FindTransitCancellationByTransitRef(ctx context.Context, transitRef string) ([]TransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading
		FROM qnm.transit_cancellation WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCancellationByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitCancellation
	for rows.Next() {
		var r TransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.InsuredName, &r.ReserveAmount, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCancellationWithinLimit5 reports on transit cancellation for the claims handler queue.
func IsTransitCancellationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsTransitCancellationWithinAppetite3 enriches transit cancellation ahead of the audit cut-off.
func IsTransitCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindTransitCancellationByRatePct returns every transit cancellation matching the rate pct.
func (s *Store) FindTransitCancellationByRatePct(ctx context.Context, ratePct float64) ([]TransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading
		FROM qnm.transit_cancellation WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCancellationByRatePct: %w", err)
	}
	defer rows.Close()
	var out []TransitCancellation
	for rows.Next() {
		var r TransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.InsuredName, &r.ReserveAmount, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCancellationByReserveAmount returns every transit cancellation matching the reserve amount.
func (s *Store) FindTransitCancellationByReserveAmount(ctx context.Context, reserveAmount float64) ([]TransitCancellation, error) {
	const q = `SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading
		FROM qnm.transit_cancellation WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCancellationByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCancellation
	for rows.Next() {
		var r TransitCancellation
		if err := rows.Scan(&r.CancellationNo, &r.TransitRef, &r.InsuredName, &r.ReserveAmount, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCancellationWithinAppetite4 extracts transit cancellation after the broker amends the slip.
func IsTransitCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

