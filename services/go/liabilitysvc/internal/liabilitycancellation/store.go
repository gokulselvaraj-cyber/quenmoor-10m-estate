// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCancellationByCancellationNo returns every liability cancellation matching the cancellation no.
func (s *Store) FindLiabilityCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]LiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity
		FROM qnm.liability_cancellation WHERE cancellation_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCancellation
	for rows.Next() {
		var r LiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SettlementDate, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityCancellationByGrossAmount returns every liability cancellation matching the gross amount.
func (s *Store) FindLiabilityCancellationByGrossAmount(ctx context.Context, grossAmount float64) ([]LiabilityCancellation, error) {
	const q = `SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity
		FROM qnm.liability_cancellation WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCancellationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCancellation
	for rows.Next() {
		var r LiabilityCancellation
		if err := rows.Scan(&r.CancellationNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SettlementDate, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCancellationWithinAuthority3 enriches liability cancellation for the claims handler queue.
func IsLiabilityCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityCancellationWithinAppetite2 archives liability cancellation once the treaty year rolls over.
func IsLiabilityCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

