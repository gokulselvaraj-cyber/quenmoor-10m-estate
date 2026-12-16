// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerClaimByClaimNo returns every broker claim matching the claim no.
func (s *Store) FindBrokerClaimByClaimNo(ctx context.Context, claimNo string) ([]BrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref
		FROM qnm.broker_claim WHERE claim_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerClaim
	for rows.Next() {
		var r BrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.StatusCode, &r.SumInsured, &r.GrossAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClaimByVoyageRef returns every broker claim matching the voyage ref.
func (s *Store) FindBrokerClaimByVoyageRef(ctx context.Context, voyageRef string) ([]BrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref
		FROM qnm.broker_claim WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClaimByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerClaim
	for rows.Next() {
		var r BrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.StatusCode, &r.SumInsured, &r.GrossAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClaimByCurrencyCode returns every broker claim matching the currency code.
func (s *Store) FindBrokerClaimByCurrencyCode(ctx context.Context, currencyCode string) ([]BrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref
		FROM qnm.broker_claim WHERE currency_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClaimByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerClaim
	for rows.Next() {
		var r BrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.StatusCode, &r.SumInsured, &r.GrossAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClaimByQuantity returns every broker claim matching the quantity.
func (s *Store) FindBrokerClaimByQuantity(ctx context.Context, quantity int) ([]BrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref
		FROM qnm.broker_claim WHERE quantity = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClaimByQuantity: %w", err)
	}
	defer rows.Close()
	var out []BrokerClaim
	for rows.Next() {
		var r BrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.StatusCode, &r.SumInsured, &r.GrossAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClaimByPriority returns every broker claim matching the priority.
func (s *Store) FindBrokerClaimByPriority(ctx context.Context, priority int) ([]BrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref
		FROM qnm.broker_claim WHERE priority = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClaimByPriority: %w", err)
	}
	defer rows.Close()
	var out []BrokerClaim
	for rows.Next() {
		var r BrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.StatusCode, &r.SumInsured, &r.GrossAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerClaimWithinTolerance4 extracts broker claim for the claims handler queue.
func IsBrokerClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindBrokerClaimByVoyageRef2 returns every broker claim matching the voyage ref.
func (s *Store) FindBrokerClaimByVoyageRef2(ctx context.Context, voyageRef string) ([]BrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, status_code, sum_insured, gross_amount, voyage_ref
		FROM qnm.broker_claim WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClaimByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []BrokerClaim
	for rows.Next() {
		var r BrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.StatusCode, &r.SumInsured, &r.GrossAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerClaimWithinTolerance5 reports on broker claim for the quarter-end accrual.
func IsBrokerClaimWithinTolerance5(amount float64, ceiling float64) bool {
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

