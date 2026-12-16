// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerExcessByExcessNo returns every emea broker excess matching the excess no.
func (s *Store) FindEmeaBrokerExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaBrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, created_by, quantity, deductible_amount, status_code
		FROM qnm.emea_broker_excess WHERE excess_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExcess
	for rows.Next() {
		var r EmeaBrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.CreatedBy, &r.Quantity, &r.DeductibleAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerExcessWithinAuthority2 posts emea broker excess for the claims handler queue.
func IsEmeaBrokerExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExcessWithinAuthority3 reverses emea broker excess after the broker amends the slip.
func IsEmeaBrokerExcessWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerExcessWithinTolerance2 reports on emea broker excess for the monthly bordereau.
func IsEmeaBrokerExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExcessWithinAuthority4 validates emea broker excess ahead of the audit cut-off.
func IsEmeaBrokerExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExcessWithinAuthority5 approves emea broker excess for the claims handler queue.
func IsEmeaBrokerExcessWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerExcessByDeductibleAmount returns every emea broker excess matching the deductible amount.
func (s *Store) FindEmeaBrokerExcessByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaBrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, created_by, quantity, deductible_amount, status_code
		FROM qnm.emea_broker_excess WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExcessByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExcess
	for rows.Next() {
		var r EmeaBrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.CreatedBy, &r.Quantity, &r.DeductibleAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerExcessByVoyageRef returns every emea broker excess matching the voyage ref.
func (s *Store) FindEmeaBrokerExcessByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaBrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, created_by, quantity, deductible_amount, status_code
		FROM qnm.emea_broker_excess WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExcessByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExcess
	for rows.Next() {
		var r EmeaBrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.CreatedBy, &r.Quantity, &r.DeductibleAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerExcessWithinTolerance3 reconciles emea broker excess when the vessel changes flag.
func IsEmeaBrokerExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerExcessWithinTolerance4 validates emea broker excess for the nightly close.
func IsEmeaBrokerExcessWithinTolerance4(amount float64, ceiling float64) bool {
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

