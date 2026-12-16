// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerHoldByHoldNo returns every emea broker hold matching the hold no.
func (s *Store) FindEmeaBrokerHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaBrokerHold, error) {
	const q = `SELECT hold_no, broker_ref, tax_amount, expiry_date, lien_flag, deductible_amount
		FROM qnm.emea_broker_hold WHERE hold_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerHold
	for rows.Next() {
		var r EmeaBrokerHold
		if err := rows.Scan(&r.HoldNo, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerHoldWithinAppetite3 reports on emea broker hold when the surveyor report arrives.
func IsEmeaBrokerHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerHoldByNetAmount returns every emea broker hold matching the net amount.
func (s *Store) FindEmeaBrokerHoldByNetAmount(ctx context.Context, netAmount float64) ([]EmeaBrokerHold, error) {
	const q = `SELECT hold_no, broker_ref, tax_amount, expiry_date, lien_flag, deductible_amount
		FROM qnm.emea_broker_hold WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerHoldByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerHold
	for rows.Next() {
		var r EmeaBrokerHold
		if err := rows.Scan(&r.HoldNo, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

