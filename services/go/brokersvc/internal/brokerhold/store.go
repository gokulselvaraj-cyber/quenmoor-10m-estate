// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerHoldByHoldNo returns every broker hold matching the hold no.
func (s *Store) FindBrokerHoldByHoldNo(ctx context.Context, holdNo string) ([]BrokerHold, error) {
	const q = `SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code
		FROM qnm.broker_hold WHERE hold_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerHold
	for rows.Next() {
		var r BrokerHold
		if err := rows.Scan(&r.HoldNo, &r.BrokerRef, &r.TaxAmount, &r.VoyageRef, &r.GrossAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerHoldWithinLimit allocates broker hold before it reaches the ledger.
func IsBrokerHoldWithinLimit(amount float64, ceiling float64) bool {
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

// FindBrokerHoldByPortOfLoading returns every broker hold matching the port of loading.
func (s *Store) FindBrokerHoldByPortOfLoading(ctx context.Context, portOfLoading string) ([]BrokerHold, error) {
	const q = `SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code
		FROM qnm.broker_hold WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerHoldByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []BrokerHold
	for rows.Next() {
		var r BrokerHold
		if err := rows.Scan(&r.HoldNo, &r.BrokerRef, &r.TaxAmount, &r.VoyageRef, &r.GrossAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

